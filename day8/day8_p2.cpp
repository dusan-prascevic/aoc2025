#include <algorithm>
#include <cmath>
#include <cstddef>
#include <fstream>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <thread>
#include <vector>

struct junction_coordinates {
  int x;
  int y;
  int z;
};

struct edge {
  double distance;
  size_t i, j; // indices of the two junctions
};

std::vector<junction_coordinates> read_input() {
  std::vector<junction_coordinates> junctions;
  // std::ifstream file("test.txt");
  std::ifstream file("input.txt");
  std::string line;

  while (std::getline(file, line)) {

    std::stringstream coordinates_ss(line);
    int x, y, z;
    char comma;
    coordinates_ss >> x >> comma >> y >> comma >> z;
    junctions.push_back({x, y, z});
  }
  return junctions;
}

double straight_line_distance(const junction_coordinates &junction1,
                              const junction_coordinates &junction2) {
  return std::sqrt(std::pow((junction1.x - junction2.x), 2) +
                   std::pow((junction1.y - junction2.y), 2) +
                   std::pow((junction1.z - junction2.z), 2));
}

std::vector<edge>
get_all_edges(const std::vector<junction_coordinates> junctions) {
  std::vector<edge> edges;
  size_t n = junctions.size();
  for (size_t i = 0; i < n; ++i) {
    for (size_t j = i + 1; j < n; ++j) {
      double distance = straight_line_distance(junctions[i], junctions[j]);
      edges.push_back({distance, i, j});
    }
  }

  // sort by distance
  std::sort(edges.begin(), edges.end(), [](const edge &a, const edge &b) {
    return a.distance < b.distance;
  });

  return edges;
}

class UnionFind {
public:
  std::vector<size_t> parent;
  size_t components;
  UnionFind(size_t n) {
    parent.resize(n);
    components = n;
    for (size_t i = 0; i < n; ++i) {
      parent[i] = i;
    }
  }
  size_t find(size_t x) {
    if (parent[x] != x) {
      parent[x] = find(parent[x]);
    }
    return parent[x];
  }
  void unite(size_t x, size_t y) {
    size_t px = find(x), py = find(y);
    if (px != py) {
      parent[px] = py;
      components--;
    }
  }
};

int main(int argc, char *argv[]) {
  auto junctions = read_input();
  auto edges = get_all_edges(junctions);
  size_t n = junctions.size();
  UnionFind uf(n);
  for (const auto &edge : edges) {
    uf.unite(edge.i, edge.j);
    if (uf.components == 1) {
      std::cout << "Fully connected!" << std::endl;
      std::cout << (junctions[edge.i].x * junctions[edge.j].x) << std::endl;
      break;
    }
  }

  return 0;
}
