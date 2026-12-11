#include "parse.h"

#include <fstream>
#include <iostream>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <numeric>
#include <cmath>
#include <cassert>
//#include "absl/strings/str_join.h"

#ifndef KEEP_ASSERTS
#define assert(x) (x)
#endif

// Function to split a string by a delimiter
std::vector<std::string> split(const std::string& str, char delimiter) {
  std::vector<std::string> tokens;
  std::string token;
  std::istringstream tokenStream(str);
  while (std::getline(tokenStream, token, delimiter)) {
    tokens.push_back(token);
  }
  return tokens;
}

std::map<std::tuple<std::string, std::string, size_t, size_t>, RuntimeValues> prior_runtimes(std::string filename) {
  std::ifstream file(filename);

  if (!file.is_open()) {
    std::cerr << "Error opening file: " << filename << std::endl;
    exit(1);
  }

  std::string line;
  std::getline(file, line); // Read and discard the header line

  std::map<std::tuple<std::string, std::string, size_t, size_t>, RuntimeValues> dataMap;

  while (std::getline(file, line)) {
    std::vector<std::string> tokens = split(line, ',');

    if (tokens.size() == 20) {
      std::string msgType = tokens[0];
      std::string progIdx = tokens[1];
      size_t msgIdx = std::stoi(tokens[2]);
      size_t varIdx = std::stoi(tokens[3]);
      // 4 is iterid
      // 5 is serlen, 6 complen, 7 enclen,
      double serRuntime = std::stod(tokens[8]);
      double compRuntime = std::stod(tokens[9]);
      double encRuntime = std::stod(tokens[10]);
      double decRuntime = std::stod(tokens[11]);
      double decompRuntime = std::stod(tokens[12]);
      double deserRuntime = std::stod(tokens[13]);

      RuntimeValues values = {serRuntime, compRuntime, encRuntime, decRuntime, decompRuntime, deserRuntime};
      dataMap[std::make_tuple(msgType, progIdx, msgIdx, varIdx)] = values;
    } else {
      std::cerr << "Invalid line format: " << line << std::endl;
    }
  }

  file.close();

  return dataMap;
}

void print_vector_stats(const std::vector<size_t>& data) {
    const auto [avg, p50, p90, p99] = get_vector_stats(data);

    // Print the results
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Average: " << avg << std::endl;
    std::cout << "P50 (Median): " << p50 << std::endl;
    std::cout << "P90: " << p90 << std::endl;
    std::cout << "P99: " << p99 << std::endl;
}

// avg, p50, p90, p99
std::tuple<double, double, double, double> get_vector_stats(const std::vector<size_t>& data) {
    if (data.empty()) {
        return std::make_tuple(0, 0, 0, 0);
    }

    // Calculate the average
    double sum = std::accumulate(data.begin(), data.end(), 0.0);
    double average = sum / data.size();

    // Create a sorted copy of the data for percentile calculations
    std::vector<size_t> sorted_data = data;
    std::sort(sorted_data.begin(), sorted_data.end());

    // Helper function to calculate percentile
    auto calculate_percentile = [&](double percentile) {
        double rank = percentile / 100.0 * (sorted_data.size() - 1);
        size_t lower_index = static_cast<size_t>(std::floor(rank));
        size_t upper_index = static_cast<size_t>(std::ceil(rank));
        if (lower_index == upper_index) {
            return static_cast<double>(sorted_data[lower_index]);
        } else {
            return static_cast<double>(sorted_data[lower_index]) + (rank - lower_index) * (sorted_data[upper_index] - sorted_data[lower_index]);
        }
    };

    double p50 = calculate_percentile(50.0);
    double p90 = calculate_percentile(90.0);
    double p99 = calculate_percentile(99.0);

    return std::make_tuple(average, p50, p90, p99);
}

void write_file(std::string outfile, const std::vector<std::tuple<size_t, size_t, size_t, size_t>>& to_file_data) {
  // write turnaround times to a file (1st line is peaktput+peakcpus, next lines are turnaround times)
  std::ofstream outputFile(outfile);
  std::cout << "Writing " << to_file_data.size() << " to " << outfile << std::endl;
  for (const auto& tup : to_file_data) {
    outputFile << std::get<0>(tup) << "," << std::get<1>(tup) << "," << std::get<2>(tup) << "," << std::get<3>(tup) << std::endl;
  }
  outputFile.close();
}
