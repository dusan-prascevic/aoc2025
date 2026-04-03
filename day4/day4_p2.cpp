#include <fstream>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

std::vector<std::string> read_diagram() {
  std::ifstream file("input.txt");
  // std::ifstream file("test.txt");
  std::vector<std::string> diagram;

  std::string line;
  while (std::getline(file, line)) {
    diagram.push_back(line);
  }

  // for (int i = 0; i < diagram.size(); ++i) {
  //   std::cout << diagram[i] << std::endl;
  // }

  return diagram;
}

std::pair<std::vector<std::string>, int>
remove_accessible_rolls(std::vector<std::string> initial_diagram) {

  int height = initial_diagram.size();
  int width = initial_diagram[0].size();

  int dx[8] = {1, -1, 0, 0, 1, 1, -1, -1};
  int dy[8] = {0, 0, 1, -1, 1, -1, 1, -1};

  int number_of_accessible_rolls = 0;
  std::vector<std::pair<int, int>> positions;

  for (int y = 0; y < height; ++y) {
    for (int x = 0; x < width; ++x) {

      if (initial_diagram[y][x] == '@') {
        int neighbouring_rolls = 0;
        for (int i = 0; i <= 7; ++i) {
          int nx = x + dx[i];
          int ny = y + dy[i];

          // boundary conditions
          if (nx < 0 || nx >= width || ny < 0 || ny >= height) {
            continue;
          }
          char neighbour = initial_diagram[ny][nx];

          if (neighbour == '@') {
            neighbouring_rolls++;
          }
        }
        if (neighbouring_rolls < 4) {
          number_of_accessible_rolls++;
          positions.emplace_back(y, x);
        }
      }
    }
  }
  std::cout << "Number of accessible rolls: " << number_of_accessible_rolls
            << std::endl;

  // update the diagram by removing accessible rolls
  std::vector<std::string> updated_diagram = initial_diagram;
  for (const auto &[y, x] : positions) {
    updated_diagram[y][x] = '.';
  }
  // for (int i = 0; i < initial_diagram.size(); ++i) {
  //   std::cout << initial_diagram[i] << std::endl;
  // }
  // std::cout << "New: " << std::endl;
  // for (int i = 0; i < updated_diagram.size(); ++i) {
  //   std::cout << updated_diagram[i] << std::endl;
  // }
  return {updated_diagram, number_of_accessible_rolls};
}

int main(int argc, char *argv[]) {
  auto diagram = read_diagram();

  int running_sum_accessible_rolls = 0;

  for (int i = 0; i <= 100; ++i) {
    auto [current_diagram, number_of_accessible_rolls] =
        remove_accessible_rolls(diagram);

    running_sum_accessible_rolls += number_of_accessible_rolls;
    diagram = current_diagram;

    if (number_of_accessible_rolls == 0) {
      break;
    }
  }
  std::cout << "Total accessible rolls: " << running_sum_accessible_rolls
            << std::endl;

  return 0;
}
