#pragma once
#include <string>
#include <vector>

struct Point {
    double x;
    double y;
};

struct FitResult {
    double p;           // Slope
    double q;           // Intercept
    double chi2;        // Total chi-square
    double reducedChi2; // chi2 / degrees of freedom (N - 2)
};

std::vector<Point> readData(const std::string& filename);
void printNLines(const std::vector<Point>& data, int n);
std::vector<double> computeMagnitudes(const std::vector<Point>& data);
FitResult fitLineAndChi2(const std::vector<Point>& data, const std::vector<Point>& errors);
double powerRecursive(double base, int exp);
std::vector<double> computePowerSeries(const std::vector<Point>& data);

void saveMagnitudesToFile(const std::string& outFilename,
                          const std::vector<Point>& data,
                          const std::vector<double>& magnitudes);

void saveFitAndChi2ToFile(const std::string& outFilename,
                          const FitResult& fit);

void savePowersToFile(const std::string& outFilename,
                      const std::vector<Point>& data,
                      const std::vector<double>& powers);