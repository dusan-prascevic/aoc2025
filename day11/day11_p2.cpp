#include <algorithm>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <tuple>
#include <unordered_map>
#include <unordered_set>
#include <vector>

std::unordered_map<std::string, std::vector<std::string>> read_input() {
  std::ifstream file("input.txt");
  std::string line;

  std::unordered_map<std::string, std::vector<std::string>> graph;

  while (std::getline(file, line)) {
    std::stringstream ss(line);
    std::string input;
    std::string output;

    ss >> input;
    if (!input.empty() && input.back() == ':') {
      input.pop_back();
    }

    while (ss >> output) {
      graph[input].push_back(output);
    }
  }
  return graph;
}

using State = std::tuple<std::string, bool, bool>;

struct StateHash {
  size_t operator()(const State &s) const {
    return std::hash<std::string>()(std::get<0>(s)) ^
           (std::hash<bool>()(std::get<1>(s)) << 1) ^
           (std::hash<bool>()(std::get<2>(s)) << 2);
  }
};

std::unordered_map<State, long long, StateHash> memo;

long long propagate(
    const std::unordered_map<std::string, std::vector<std::string>> &graph,
    const std::string &input, std::unordered_set<std::string> &visited,
    bool has_dac, bool has_fft) {

  State state = std::make_tuple(input, has_dac, has_fft);
  auto cache_it = memo.find(state);
  if (cache_it != memo.end()) {
    return cache_it->second;
  }

  if (visited.count(input)) {
    return 0;
  }

  if (input == "dac")
    has_dac = true;
  if (input == "fft")
    has_fft = true;

  visited.insert(input);

  long long count = 0;

  auto it = graph.find(input);
  if (it != graph.end()) {
    for (const auto &out : it->second) {
      if (out == "out") {
        if (has_dac && has_fft) {
          count++;
        }
      } else {
        count += propagate(graph, out, visited, has_dac, has_fft);
      }
    }
  }

  visited.erase(input);

  memo[state] = count;
  return count;
}

int main(int argc, char *argv[]) {
  auto graph = read_input();

  std::unordered_set<std::string> visited;
  long long total = propagate(graph, "svr", visited, false, false);

  std::cout << "Total paths from svr through dac and fft to out: " << total
            << std::endl;

  return 0;
}
