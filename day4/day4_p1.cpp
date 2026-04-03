#include <fstream>
#include <iostream>
#include <string>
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

int main(int argc, char *argv[]) {
  auto diagram = read_diagram();

  int height = diagram.size();
  int width = diagram[0].size();

  int dx[8] = {1, -1, 0, 0, 1, 1, -1, -1};
  int dy[8] = {0, 0, 1, -1, 1, -1, 1, -1};

  int number_of_accessible_rolls = 0;

  for (int y = 0; y < height; ++y) {
    for (int x = 0; x < width; ++x) {

      if (diagram[y][x] == '@') {
        int neighbouring_rolls = 0;
        for (int i = 0; i <= 7; ++i) {
          int nx = x + dx[i];
          int ny = y + dy[i];

          // boundary conditions
          if (nx < 0 || nx >= width || ny < 0 || ny >= height) {
            continue;
          }
          char neighbour = diagram[ny][nx];

          if (neighbour == '@') {
            neighbouring_rolls++;
          }
        }
        if (neighbouring_rolls < 4) {
          number_of_accessible_rolls++;
        }
      }
    }
  }

  std::cout << "Number of accessible rolls: " << number_of_accessible_rolls
            << std::endl;

  return 0;
}
