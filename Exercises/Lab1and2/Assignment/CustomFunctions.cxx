#include "CustomFunctions.h"
#include <cmath>
#include <fstream>
#include <iostream>
#include <sstream>

std::vector<Point> readData(const std::string& filename) {
    std::vector<Point> data;
    std::ifstream infile(filename);
    if (!infile.is_open()) {
        std::cerr << "Error: Could not open file -> " << filename << "\n";
        return data;
    }

    std::string line;
    // Skip header line
    std::getline(infile, line);

    while (std::getline(infile, line)) {
        if (line.empty()) continue;
        for (char& c : line) {
            if (c == ',') c = ' ';
        }
        std::stringstream ss(line);
        Point p;
        if (ss >> p.x >> p.y) {
            data.push_back(p);
        }
    }
    return data;
}

void printNLines(const std::vector<Point>& data, int n) {
    if (n < 0) {
        std::cerr << "Warning: Number of lines cannot be negative.\n";
        return;
    }
    if (static_cast<size_t>(n) > data.size()) {
        std::cout << "Warning: Requested number of lines (" << n
                  << ") exceeds total data points (" << data.size()
                  << "). Printing all available data:\n";
        n = static_cast<int>(data.size());
    }
    for (int i = 0; i < n; ++i) {
        std::cout << i + 1 << ": x = " << data[i].x << ", y = " << data[i].y << "\n";
    }
}

std::vector<double> computeMagnitudes(const std::vector<Point>& data) {
    std::vector<double> magnitudes;
    magnitudes.reserve(data.size());
    for (const Point& p : data) {
        magnitudes.push_back(std::hypot(p.x, p.y));
    }
    return magnitudes;
}

FitResult fitLineAndChi2(const std::vector<Point>& data, const std::vector<Point>& errors) {
    FitResult res{0.0, 0.0, 0.0, 0.0};
    const size_t N = data.size();
    if (N < 2 || errors.size() < N) {
        std::cerr << "Error: Insufficient data or error points for linear fit.\n";
        return res;
    }

    double sumX = 0.0;
    double sumY = 0.0;
    double sumXY = 0.0;
    double sumX2 = 0.0;

    for (size_t i = 0; i < N; ++i) {
        sumX += data[i].x;
        sumY += data[i].y;
        sumXY += data[i].x * data[i].y;
        sumX2 += data[i].x * data[i].x;
    }

    double denom = static_cast<double>(N) * sumX2 - sumX * sumX;
    if (denom == 0.0) {
        std::cerr << "Error: Denominator is zero in least squares fit.\n";
        return res;
    }

    res.p = (static_cast<double>(N) * sumXY - sumX * sumY) / denom;
    res.q = (sumX2 * sumY - sumXY * sumX) / denom;

    double chi2 = 0.0;
    for (size_t i = 0; i < N; ++i) {
        double expected = res.p * data[i].x + res.q;
        double sigma = errors[i].y;
        if (sigma > 0.0) {
            double diff = data[i].y - expected;
            chi2 += (diff * diff) / (sigma * sigma);
        }
    }

    res.chi2 = chi2;
    res.reducedChi2 = (N > 2) ? (chi2 / static_cast<double>(N - 2)) : 0.0;
    return res;
}

double powerRecursive(double base, int exp) {
    if (exp == 0) {
        return 1.0;
    }
    if (exp < 0) {
        if (base == 0.0) return 0.0;
        return 1.0 / powerRecursive(base, -exp);
    }
    return base * powerRecursive(base, exp - 1);
}

void fillPowerRecursive(const std::vector<Point>& data, std::vector<double>& results, size_t index) {
    if (index >= data.size()) {
        return;
    }
    int exponent = static_cast<int>(std::round(data[index].y));
    results.push_back(powerRecursive(data[index].x, exponent));
    fillPowerRecursive(data, results, index + 1);
}

std::vector<double> computePowerSeries(const std::vector<Point>& data) {
    std::vector<double> results;
    results.reserve(data.size());
    fillPowerRecursive(data, results, 0);
    return results;
}

void saveMagnitudesToFile(const std::string& outFilename,
                          const std::vector<Point>& data,
                          const std::vector<double>& magnitudes) {
    std::ofstream outfile(outFilename);
    if (!outfile.is_open()) {
        std::cerr << "Error: Could not open output file -> " << outFilename << "\n";
        return;
    }
    outfile << "index x y r\n";
    for (size_t i = 0; i < data.size() && i < magnitudes.size(); ++i) {
        outfile << (i + 1) << " " << data[i].x << " " << data[i].y << " " << magnitudes[i] << "\n";
    }
}

void saveFitAndChi2ToFile(const std::string& outFilename,
                          const FitResult& fit) {
    std::ofstream outfile(outFilename);
    if (!outfile.is_open()) {
        std::cerr << "Error: Could not open output file -> " << outFilename << "\n";
        return;
    }
    outfile << "p " << fit.p << "\n";
    outfile << "q " << fit.q << "\n";
    outfile << "chi2 " << fit.chi2 << "\n";
    outfile << "reduced_chi2 " << fit.reducedChi2 << "\n";
}

void savePowersToFile(const std::string& outFilename,
                      const std::vector<Point>& data,
                      const std::vector<double>& powers) {
    std::ofstream outfile(outFilename);
    if (!outfile.is_open()) {
        std::cerr << "Error: Could not open output file -> " << outFilename << "\n";
        return;
    }
    outfile << "index x y_round x_pow_y\n";
    for (size_t i = 0; i < data.size() && i < powers.size(); ++i) {
        int yInt = static_cast<int>(std::round(data[i].y));
        outfile << (i + 1) << " " << data[i].x << " " << yInt << " " << powers[i] << "\n";
    }
}