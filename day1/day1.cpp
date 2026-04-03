#include <cstdlib>
#include <fstream>
#include <iostream>
#include <iterator>
#include <ostream>
#include <regex>
#include <string>

// starting location of the dial
int dial = 50;
int counter_dial_at_0 = 0;
int counter_crossed_0 = 0;

int main() {
  // std::ifstream file("test.txt");
  std::ifstream file("input.txt");
  std::string line;

  while (std::getline(file, line)) {

    std::cout << "Position: " << dial << "\n";

    const int value = std::stoi(line.substr(1, line.size() - 1));
    const int mod_value = value % 100;
    counter_crossed_0 += value / 100;

    if (line[0] == 'R') {
      dial += mod_value;
      if (dial > 99) {
        counter_crossed_0++;
        dial = dial - 100;
      }
    } else {
      const int previous_position = dial;
      dial -= mod_value;
      if (dial < 0) {
        if (previous_position != 0)
          counter_crossed_0++;
        dial = dial + 100;
      }
      if (dial == 0)
        counter_crossed_0++;
    }

    std::cout << "Instruction: " << line << " -> Result: " << dial << "\n";
    if (dial == 0) {
      ++counter_dial_at_0;
    }
  }
  std::cout << "Counter was at 0 exactly " << counter_dial_at_0 << " times."
            << "\n";
  std::cout << "Counter crossed 0 exactly " << counter_crossed_0 << " times."
            << std::endl;
}
