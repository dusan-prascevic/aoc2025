#include <cstddef>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

std::vector<std::string> read_input() {
  // std::ifstream file("test.txt");
  std::ifstream file("input.txt");
  std::string line;
  std::vector<std::string> grid;

  while (std::getline(file, line)) {
    grid.push_back(line);
  }
  return grid;
}

void update_grid(std::vector<std::string> &start_grid) {

  // std::cout << "Start state: " << std::endl;
  // for (auto row : start_grid) {
  //   std::cout << row << std::endl;
  // }
  // std::cout << "" << std::endl;

  std::vector<std::string> current_grid;
  int iter = 0;
  int beam_split_counter = 0;
  for (size_t row = 0; row < start_grid.size() - 1; row++) {
    // start
    if (row == 0) {
      int starting_col = start_grid[0].find('S');
      current_grid = start_grid;
      current_grid[1][starting_col] = '|';
      iter++;
    } else {
      int beam_col = current_grid[row].find('|'); // first position
      while (beam_col != std::string::npos) {
        if (current_grid[row + 1][beam_col] == '.') {
          current_grid[row + 1][beam_col] = '|';
        } else if (current_grid[row + 1][beam_col] == '^') {
          current_grid[row + 1][beam_col + 1] =
              '|'; // edges might be problematic - add a check
          current_grid[row + 1][beam_col - 1] = '|';

          beam_split_counter++;
        }
        beam_col = current_grid[row].find('|', beam_col + 1); // other positions
      }
      iter++;
    }

    // std::cout << "Iteration: " << iter << std::endl;
    // for (auto row : current_grid) {
    //   std::cout << row << std::endl;
    // }
    // std::cout << "" << std::endl;
  }

  std::cout << "Beam split: " << beam_split_counter << " times." << std::endl;
}

int main(int argc, char *argv[]) {
  auto grid = read_input();
  int total_paths = 0;

  update_grid(grid);

  return 0;
}
