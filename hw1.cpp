#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <stdexcept>


// Function to read records from a file into vectors
void readFile(const std::string& filename, std::vector<std::string>& from, std::vector<std::string>& to, std::vector<double>& price) {
    //Check if the file is readable
    std::ifstream infile(filename);
    if (!infile) {
        throw std::runtime_error("Cannot read file " + filename);
    }
    
    std::string fromValue, toValue;
    double priceValue;

    while (infile >> fromValue >> toValue >> priceValue) {
        from.push_back(fromValue);
        to.push_back(toValue);
        price.push_back(priceValue);
    }

    infile.close();
}

// Function to create a file, check if it exists, and write details into it
void writeFile(const std::string& filename, const std::vector<std::string>& from, const std::vector<std::string>& to, const std::vector<double>& price) {
    int numOfLines=from.size();
    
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

    // Write each flight detail with a spaces format between each value
    for (size_t i = 0; i < numOfLines; ++i) {
        outfile << from[i] << " " << to[i] << " " << price[i] << "\n";
    }
    std::cout << "\nFile " << filename << " created!!!\n" << std::endl;
    outfile.close();
}

// Update the flights
void updateFlights(const std::string& filename,std::vector<std::string>& from, std::vector<std::string>& to, std::vector<double>& price) {
    for (size_t i = 0; i < from.size(); ++i) {
        // Swap from and to values
        std::swap(from[i], to[i]);

        // Add 10% to price
        price[i] = price[i] * 1.10;
    }
    std::cout<< "\nFile" << filename << " Updated!!!\n" << std::endl;
}

//The main program to check the methods using try and catch in order to throw any exception
int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr << "You need to use this format - ./hw1.out <input> <output>\n";
        return 1;
    }
    try {
        std::vector<std::string> from, to;
        std::vector<double> price;

        // Read data from file
        readFile(argv[1], from, to, price);

        // Update the data
        updateFlights(argv[2],from, to, price);

        // Write the new data to new file
        writeFile(argv[2], from, to, price);


    } catch (const std::exception& e) {
        std::cerr << "Error " << e.what() << "\n";
        return 1;
    }

    return 0;
}
