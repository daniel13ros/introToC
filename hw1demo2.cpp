// Written by Daniel Rosman 211765565
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <stdexcept>

// Define a struct to store the flight details data
struct Flight {
    std::string from;
    std::string to;
    double price;

    Flight(const std::string& from, const std::string& to, double price)
        : from(from), to(to), price(price) {}
};

// Function that read records from a file into a vector
std::vector<Flight> readFile(const std::string& filename) {
    std::ifstream infile(filename);
    if (!infile) {
        throw std::runtime_error("Cannot read file " + filename);
    }

    std::vector<Flight> flights;
    std::string from, to;
    double price;

    while (infile >> from >> to >> price) {
        flights.emplace_back(from, to, price);
    }

    infile.close();
    return flights;
}

// Function to create a file, check if it exists, and write details into it
void writeFile(const std::string& filename, const std::vector<Flight>& flights) {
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
    for (const auto& flight : flights) {
        outfile << flight.from << " " << flight.to << " " << flight.price << "\n";
    }
    std::cout<<"\nFile "<< filename <<" creadted !!! \n"<<std::endl;
    outfile.close();
}

// Update flights
void updateFlights(std::vector<Flight>& flights) {
    for (auto& flight : flights) {
        // Swap from and to values
        std::swap(flight.from, flight.to);

        // Add 10% to price
        flight.price = flight.price * 1.10;
    }
}

int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr << "use this format - hw1.cpp <input> <output>\n";
        return 1;
    }

    try {
        // Read data from file
        std::vector<Flight> flights = readFile(argv[1]);

        // update the data
        updateFlights(flights);

        // Write the new data to new file
        writeFile(argv[2], flights);

        std::cout << "File updated\n";

    } catch (const std::exception& e) {
        std::cerr << "Error " << e.what() << "\n";
        return 1;
    }

    return 0;
}
