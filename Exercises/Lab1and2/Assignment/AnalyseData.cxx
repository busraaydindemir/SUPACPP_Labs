#include "CustomFunctions.h"
#include <cmath>
#include <iostream>
#include <string>

int main() {
    std::string filename = "../input2D_float.txt";
    std::string errFilename = "../error2D_float.txt";

    std::vector<Point> data = readData(filename);
    std::vector<Point> errors = readData(errFilename);

    if (data.empty() || errors.empty()) {
        return 1;
    }

    int n = 0;
    std::cout << "How many lines would you like to print (N)? ";
    std::cin >> n;
    printNLines(data, n);

    int choice = 0;
    std::cout << "\nChoose task to run and save to file:\n";
    std::cout << "1 - Vector magnitudes (magnitudes.txt)\n";
    std::cout << "2 - Linear fit & chi2 (fit_chi2.txt)\n";
    std::cout << "3 - x^y without for loop or pow (powers.txt)\n";
    std::cout << "Choice: ";
    std::cin >> choice;

    if (choice == 1) {
        std::vector<double> magnitudes = computeMagnitudes(data);
        saveMagnitudesToFile("magnitudes.txt", data, magnitudes);
        std::cout << "Saved to magnitudes.txt\n";
    } else if (choice == 2) {
        FitResult fit = fitLineAndChi2(data, errors);
        std::cout << "Least Squares Linear Fit: y = " << fit.p << " * x + " << fit.q << "\n";
        std::cout << "Chi-square (chi2): " << fit.chi2 << "\n";
        std::cout << "Reduced Chi-square (chi2 / ndf): " << fit.reducedChi2 << "\n";
        saveFitAndChi2ToFile("fit_chi2.txt", fit);
        std::cout << "Saved to fit_chi2.txt\n";
    } else if (choice == 3) {
        std::vector<double> powers = computePowerSeries(data);
        savePowersToFile("powers.txt", data, powers);
        std::cout << "Saved to powers.txt\n";
    } else {
        std::cout << "Invalid choice.\n";
    }

    return 0;
}