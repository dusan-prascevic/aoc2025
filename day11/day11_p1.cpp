#include <algorithm>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

std::unordered_map<std::string, std::vector<std::string>> read_input() {
  // std::ifstream file("test.txt");
  std::ifstream file("input.txt");
  std::string line;

  std::unordered_map<std::string, std::vector<std::string>> graph;

  while (std::getline(file, line)) {

    std::stringstream ss(line);

    std::string input;
    std::string output;

    ss >> input;
    if (input.back() == ':') {
      input.pop_back();
    }
    // std::cout << input << std::endl;

    while (ss >> output) {
      graph[input].push_back(output);
    }
  }
  return graph;
}

void propagate(std::unordered_map<std::string, std::vector<std::string>> graph,
               std::string input, int &counter) {
  std::vector<std::string> outputs;

  for (auto out : graph[input]) {
    if (out != "out") {
      propagate(graph, out, counter);
    } else {
      // std::cout << "Out found" << std::endl;
      counter++;
    }
  }
}

int main(int argc, char *argv[]) {

  auto graph = read_input();

  // for (auto out : graph["you"]) {
  //   std::cout << out << std::endl;
  // }
  int counter = 0;
  std::vector<std::string> path;
  propagate(graph, "you", counter);

  std::cout << counter << std::endl;

  return 0;
}
