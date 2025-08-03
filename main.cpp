#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <numeric>      // For std::accumulate
#include <algorithm>
#include <iomanip>

// Function to calculate the Greatest Common Divisor (GCD) using Euclid's algorithm
// This is a helper function needed to calculate the LCM efficiently.
long long gcd(long long a, long long b) {
    while (b) {
        a %= b;
        std::swap(a, b);
    }
    return a;
}

// Function to calculate the Least Common Multiple (LCM) of two numbers.
// We use 'long long' to handle results that might become very large.
long long lcm(long long a, long long b) {
    if (a == 0 || b == 0) return 0;
    // Calculate as (a / gcd(a, b)) * b to prevent potential overflow from (a * b)
    return (a / gcd(a, b)) * b;
}

// Helper function to check if all elements in a vector are 1.
bool areAllOnes(const std::vector<int>& numbers) {
    for (int num : numbers) {
        if (num != 1) {
            return false;
        }
    }
    return true;
}

// Function to print the decomposition table for the LCM calculation.
void printLcmDecompositionTable(std::vector<int> numbers) {
    if (numbers.empty()) {
        std::cout << "No numbers were entered." << std::endl;
        return;
    }

    std::vector<int> factors;
    std::vector<std::vector<int>> tableHistory;
    tableHistory.push_back(numbers);

    int divisor = 2;

    while (!areAllOnes(numbers)) {
        bool wasDivisor = false;
        
        // Check if the current divisor divides at least one number in the list.
        for (int num : numbers) {
            if (num > 1 && num % divisor == 0) {
                wasDivisor = true;
                break;
            }
        }

        if (wasDivisor) {
            factors.push_back(divisor);
            // Apply the division. If a number is not divisible, it remains unchanged.
            for (size_t i = 0; i < numbers.size(); ++i) {
                if (numbers[i] % divisor == 0) {
                    numbers[i] /= divisor;
                }
            }
            tableHistory.push_back(numbers);
        } else {
            // If it didn't divide any number, move to the next divisor.
            divisor++;
        }
    }

    // Print the formatted table
    std::cout << "\n--- LCM Decomposition Table ---\n" << std::endl;
    for (size_t i = 0; i < tableHistory.size(); ++i) {
        if (i < factors.size()) {
            std::cout << std::setw(4) << factors[i] << " | ";
        } else {
            // For the last row of 1s
            std::cout << "     | ";
        }

        for (int num : tableHistory[i]) {
            std::cout << std::setw(6) << num << " ";
        }
        std::cout << std::endl;
        if (i < tableHistory.size() - 1) {
             std::cout << "     " << std::string(numbers.size() * 7, '-') << std::endl;
        }
    }
}

int main() {
    std::vector<int> numbers;
    std::string inputLine;
    int currentNumber;

    std::cout << "Enter the numbers on a single line, separated by spaces, then press Enter:" << std::endl;

    // Read the entire line of input from the user
    std::getline(std::cin, inputLine);

    // Create a stringstream from the input line to process it
    std::stringstream ss(inputLine);

    // Extract each number from the stringstream and add it to the vector
    while (ss >> currentNumber) {
        if (currentNumber > 0) {
            numbers.push_back(currentNumber);
        } else {
            std::cout << "Warning: A non-positive number (" << currentNumber << ") was ignored." << std::endl;
        }
    }

    if (numbers.empty()) {
        std::cout << "No valid numbers were entered on the line." << std::endl;
        return 0;
    }
    
    if (numbers.size() == 1) {
        std::cout << "\nThe Least Common Multiple is: " << numbers[0] << std::endl;
        printLcmDecompositionTable(numbers);
        return 0;
    }

    // Print the LCM decomposition table
    printLcmDecompositionTable(numbers);

    // Calculate the LCM of all numbers in the vector
    // Start with the first number and use 'long long' for the result to prevent overflow
    long long lcmResult = numbers[0];
    for (size_t i = 1; i < numbers.size(); ++i) {
        lcmResult = lcm(lcmResult, numbers[i]);
    }

    std::cout << "\n=============================================" << std::endl;
    std::cout << "The Least Common Multiple (LCM) of the entered numbers is: " << lcmResult << std::endl;
    std::cout << "=============================================\n" << std::endl;

    return 0;
}
