#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <stdexcept>

// Define a struct to store the flight details data
struct Details {
    std::string from;
    std::string to;
    double price;

    Details(const std::string& from, const std::string& to, double price)
        : from(from), to(to), price(price) {}
};

// Function to create a file, check if it exists, and write details into it
void createFileAndWriteObjects(const std::string& filename, const std::vector<Details>& details) {
    // Check if file already exists
    std::ifstream infile(filename);
    if (infile.good()) {
        throw std::runtime_error("File already exists: " + filename);
    }
    infile.close();

    // Create the file
    std::ofstream outfile(filename);
    if (!outfile) {
        throw std::runtime_error("Failed to create file: " + filename);
    }
    //Write each flight detail with a spaces format between each value
    for (const auto& detail : details) {
        outfile << detail.from << " " << detail.to << " " << detail.price << "\n";
    }
    std::cout<<"\nFile "<< filename <<" creadted !!! \n"<<std::endl;
    outfile.close();
}

// Function to read records from a file into a vector
std::vector<Details> readFileToVector(const std::string& filename) {
    std::ifstream infile(filename);
    if (!infile) {
        throw std::runtime_error("File not found: " + filename);
    }

    std::vector<Details> details;
    std::string line;

    while (std::getline(infile, line)) {
        size_t pos1 = line.find(' ');
        size_t pos2 = line.rfind(' ');

        if (pos1 == std::string::npos || pos2 == std::string::npos || pos1 == pos2) {
            throw std::runtime_error("Invalid detail format in file: " + line);
        }

        std::string from = line.substr(0, pos1);
        std::string to = line.substr(pos1 + 1, pos2 - pos1 - 1);
        double price = std::stod(line.substr(pos2 + 1));

        details.emplace_back(from, to, price);
    }

    infile.close();
    return details;
}

int main() {
    try {
        // Example records
        std::vector<Details> detailses = {
            {"TLV", "LON", 200},
            {"TLV", "TUR", 50},
            {"GRS", "ITL", 130}
        };

        // Create and write the To Flights into input.txt
        std::string inputFile = "input.txt";
        createFileAndWriteObjects(inputFile, detailses);

        // Read details from the file
        std::vector<Details> loadedd_detailses = readFileToVector(inputFile);

        // Print the loaded details before
        std::cout<<"Flights To:"<<std::endl;
        for (const auto& details : loadedd_detailses) {
            std::cout << "From: " << details.from << ", To: " << details.to<< ", Price: " << details.price << "\n";
        }

        //Changes the values with swap method
        for (auto& details : loadedd_detailses) {
            std::swap(details.from,details.to);
            details.price=details.price*1.10;
        }

        // Print the loaded details after
        std::cout<<"\nReturn Flights:"<<std::endl;
        for (const auto& details : loadedd_detailses) {
            std::cout << "From: " << details.from << ", To: " << details.to<< ", Price: " << details.price << "\n";
        }

        // Create and write the Return Flights into output.txt
        std::string outputFile = "output.txt";
        createFileAndWriteObjects(outputFile, loadedd_detailses);


    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
    }

    return 0;
}

