#include <algorithm>
#include <fstream>
#include <iostream>
#include <ostream>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

std::pair<std::vector<std::pair<long, long>>, std::vector<long>> read_input() {
  // std::ifstream file("test.txt");
  std::ifstream file("input.txt");
  std::string line;

  bool reading_ranges = true;
  std::vector<std::pair<long, long>> ranges;
  std::vector<long> IDs;

  while (std::getline(file, line)) {

    if (line == "") {
      reading_ranges = false;
      continue;
    }

    if (reading_ranges) {
      std::stringstream pair_ss(line);
      long lower, upper; // range
      char hyphen;

      pair_ss >> lower >> hyphen >> upper;
      ranges.push_back({lower, upper});

    } else {
      IDs.push_back(std::stol(line));
    }
  }

  return {ranges, IDs};
}

int main(int argc, char *argv[]) {
  auto [ranges, IDs] = read_input();

  int valid_id_counter = 0;
  for (int i = 0; i < IDs.size(); i++) {
    // std::cout << IDs[i] << std::endl;
    for (int j = 0; j < ranges.size(); j++) {
      // std::cout << ranges[i].first << " - " << ranges[i].second << std::endl;
      if (IDs[i] >= ranges[j].first & IDs[i] <= ranges[j].second) {
        // ID is valid
        // std::cout << "ID: " << IDs[i] << " is valid!" << std::endl;
        valid_id_counter++;
        break;
      }
    }
  }

  // max fresh IDs
  // first sort the ranges
  std::sort(ranges.begin(), ranges.end());

  for (int r = 0; r < ranges.size(); r++) {
  }

  long long max_fresh_id_counter = 0;
  long max_upper_range = 0;
  for (int i = 0; i < ranges.size(); i++) {
    // std::cout << ranges[i].first << "-" << ranges[i].second << std::endl;

    long fresh_id_per_range = 0;

    if (ranges[i].first <= max_upper_range &
        ranges[i].second > max_upper_range) {
      fresh_id_per_range = (ranges[i].second - max_upper_range);
    } else if (ranges[i].first <= max_upper_range &
               ranges[i].second <= max_upper_range) {
      continue;
    } else {
      fresh_id_per_range = (ranges[i].second - ranges[i].first + 1);
    }
    // std::cout << fresh_id_per_range << std::endl;
    max_fresh_id_counter += fresh_id_per_range;

    if (ranges[i].second > max_upper_range) {
      max_upper_range = ranges[i].second;
    }
  }

  std::cout << "Total valid IDs: " << valid_id_counter << std::endl;
  std::cout << "Max fresh IDs: " << max_fresh_id_counter << std::endl;

  return 0;
}
