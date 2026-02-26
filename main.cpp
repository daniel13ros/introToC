#include "std_lib_facilities.h" // כולל את הספרייה הסטנדרטית של Stroustrup
#include <pthread.h> // ספרייה לניהול חוטים
#include <map> // ספרייה למבני נתונים מסוג map
#include <vector> // ספרייה למבני נתונים מסוג vector
#include <unistd.h> // ספרייה לפונקציות מערכת כמו close
#include <netinet/in.h> // ספרייה לתקשורת רשת
#include <cstring> // ספרייה למניפולציות על מחרוזות

using namespace std;

map<string, vector<string>> msgs; // מפה של הודעות לפי שם לקוח
map<string, int> sockets;         // מפה של סוקטים לפי שם לקוח
vector<pthread_t> threads;       // רשימת החוטים שנוצרו

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER; // נעילה לתקשורת בין חוטים

void *handle_client(void *arg) { // פונקציה לטיפול בלקוח חדש
    int client_socket = *(int *)arg; // סוקט הלקוח
    char buffer[1024]; // חוצץ לקריאת נתונים
    string client_name; // שם הלקוח

    // קבלת שם הלקוח בשורה הראשונה
    recv(client_socket, buffer, sizeof(buffer), 0); // קריאה מהסוקט
    client_name = string(buffer); // המרת החוצץ למחרוזת
    client_name.erase(client_name.find_last_not_of(" \n\r") + 1); // הסרת תווים מיותרים

    pthread_mutex_lock(&mutex); // נעילת גישה לנתונים משותפים
    sockets[client_name] = client_socket; // שמירת סוקט הלקוח
    msgs[client_name] = vector<string>(); // יצירת וקטור הודעות עבור הלקוח
    cout << "Registered client: \"" << client_name << "\"" << endl; // הדפסת שם הלקוח
    pthread_mutex_unlock(&mutex); // שחרור הנעילה

    while (true) { // לולאה לקריאת הודעות מהלקוח
        memset(buffer, 0, sizeof(buffer)); // איפוס החוצץ
        int bytes_received = recv(client_socket, buffer, sizeof(buffer), 0); // קריאת הודעה
        if (bytes_received <= 0) break; // יציאה אם החיבור נותק

        string message(buffer); // המרת החוצץ למחרוזת
        message.erase(message.find_last_not_of(" \n\r") + 1); // הסרת תווים מיותרים

        cout << "Received message: \"" << message << "\" from client: \"" << client_name << "\"" << endl; // הדפסת ההודעה

        if (message == "exit") { // בדיקת פקודת יציאה
            cout << "Client \"" << client_name << "\" requested to exit." << endl; // הודעה על יציאה
            break; // יציאה מהלולאה
        }

        size_t space_pos = message.find(' '); // מיקום הרווח הראשון
        if (space_pos == string::npos) { // בדיקת פורמט הודעה
            string error_msg = "Error: Invalid message format.\n"; // הודעת שגיאה
            send(client_socket, error_msg.c_str(), error_msg.size(), 0); // שליחת שגיאה ללקוח
            continue; // המשך בלולאה
        }

        string target_client = message.substr(0, space_pos); // חילוץ שם הלקוח היעד
        string text = message.substr(space_pos + 1); // חילוץ תוכן ההודעה

        pthread_mutex_lock(&mutex); // נעילת גישה לנתונים משותפים
        if (msgs.count(target_client)) { // בדיקה אם הלקוח קיים
            msgs[target_client].push_back(client_name + ": " + text +"\n"); // הוספת ההודעה לרשימת ההודעות
        } else {
            string error_msg = "Error: User " + target_client + " not found.\n"; // הודעת שגיאה
            send(client_socket, error_msg.c_str(), error_msg.size(), 0); // שליחת שגיאה ללקוח
        }
        pthread_mutex_unlock(&mutex); // שחרור הנעילה
    }

    close(client_socket); // סגירת הסוקט
    pthread_mutex_lock(&mutex); // נעילת גישה לנתונים משותפים
    sockets.erase(client_name); // מחיקת סוקט הלקוח מהמפה
    msgs.erase(client_name); // מחיקת הודעות הלקוח מהמפה
    cout << "Client \"" << client_name << "\" disconnected." << endl; // הודעה על ניתוק הלקוח
    pthread_mutex_unlock(&mutex); // שחרור הנעילה

    return nullptr; // סיום הפונקציה
}

void *message_dispatcher(void *arg) { // פונקציה לשליחת הודעות ללקוחות
    while (true) { // לולאה אינסופית לשליחת הודעות
        pthread_mutex_lock(&mutex); // נעילת גישה לנתונים משותפים
        for (auto &entry : msgs) { // מעבר על כל ההודעות
            string client_name = entry.first; // שם הלקוח
            vector<string> &client_msgs = entry.second; // רשימת ההודעות
            int client_socket = sockets[client_name]; // סוקט הלקוח

            while (!client_msgs.empty()) { // כל עוד יש הודעות לשלוח
                string msg = client_msgs.front(); // קבלת ההודעה הראשונה
                client_msgs.erase(client_msgs.begin()); // הסרת ההודעה מהרשימה
                send(client_socket, msg.c_str(), msg.size(), 0); // שליחת ההודעה ללקוח
            }
        }
        pthread_mutex_unlock(&mutex); // שחרור הנעילה
        usleep(1000); // הפסקה קצרה למניעת עומס
    }
    return nullptr; // סיום הפונקציה
}

int main(int argc, char *argv[]) { // פונקציית הראשית של התוכנית
    if (argc != 2) { // בדיקת מספר הפרמטרים
        cerr << "Usage: ./a.out <port>\n"; // הדפסת שגיאה
        return 1; // יציאה עם קוד שגיאה
    }

    int port = stoi(argv[1]); // המרת הפרמטר לפורט
    int server_socket = socket(AF_INET, SOCK_STREAM, 0); // יצירת סוקט שרת

    sockaddr_in server_addr{}; // מבנה כתובת השרת
    server_addr.sin_family = AF_INET; // סוג הכתובת (IPv4)
    server_addr.sin_addr.s_addr = INADDR_ANY; // כל הכתובות המקומיות
    server_addr.sin_port = htons(port); // הגדרת הפורט

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) { // קשירת הסוקט לכתובת
        cerr << "Error: Cannot bind socket.\n"; // הודעת שגיאה
        return 1; // יציאה עם קוד שגיאה
    }

    listen(server_socket, 5); // האזנה לחיבורים נכנסים
    cout << "Server listening on port " << port << "...\n"; // הודעה על התחלת האזנה

    pthread_t dispatcher_thread; // יצירת חוט לשיגור הודעות
    pthread_create(&dispatcher_thread, nullptr, message_dispatcher, nullptr); // הפעלת החוט
    threads.push_back(dispatcher_thread); // הוספת החוט לרשימה

    while (true) { // לולאה לטיפול בחיבורים נכנסים
        sockaddr_in client_addr; // מבנה כתובת הלקוח
        socklen_t client_len = sizeof(client_addr); // גודל מבנה הכתובת
        int client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_len); // קבלת חיבור נכנס

        if (client_socket < 0) { // בדיקת תקינות החיבור
            cerr << "Error: Cannot accept connection.\n"; // הודעת שגיאה
            continue; // המשך ללולאה הבאה
        }

        pthread_t client_thread; // יצירת חוט לטיפול בלקוח
        pthread_create(&client_thread, nullptr, handle_client, &client_socket); // הפעלת החוט
        threads.push_back(client_thread); // הוספת החוט לרשימה
    }

    close(server_socket); // סגירת סוקט השרת
    return 0; // סיום התוכנית
}
