#include <algorithm>
#include <climits>
#include <cmath>
#include <cstddef>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <ostream>
#include <sstream>
#include <string>
#include <vector>

#include <boost/geometry.hpp>

struct TileLocation {
  long x, y;
};

struct Edge {
  TileLocation start, end;
};

struct RectangleInfo {
  long area;
  std::vector<Edge> edges;
};

using point =
    boost::geometry::model::point<long, 2, boost::geometry::cs::cartesian>;
using polygon = boost::geometry::model::polygon<point>;

std::vector<TileLocation> read_input() {
  std::vector<TileLocation> locations;
  // std::ifstream file("test.txt");
  std::ifstream file("input.txt");
  std::string line;
  while (std::getline(file, line)) {
    std::stringstream coordinates_ss(line);
    long x, y;
    char comma;
    coordinates_ss >> x >> comma >> y;
    locations.push_back({x, y});
  }
  return locations;
}

long rectangle_area(const TileLocation &tile1, const TileLocation &tile2) {
  long area;
  area = (std::abs(tile1.x - tile2.x) + 1) * (std::abs(tile1.y - tile2.y) + 1);
  return area;
}

std::vector<Edge> rectangle_edges(const TileLocation &tile1,
                                  const TileLocation &tile2) {
  std::vector<Edge> edges;
  edges.push_back({{tile1.x, tile1.y}, {tile2.x, tile1.y}});
  edges.push_back({{tile1.x, tile1.y}, {tile1.x, tile2.y}});
  edges.push_back({{tile1.x, tile2.y}, {tile2.x, tile2.y}});
  edges.push_back({{tile2.x, tile1.y}, {tile2.x, tile2.y}});

  return edges;
}

int main(int argc, char *argv[]) {
  auto red_tiles = read_input();

  long max_area = 0;
  for (size_t i = 0; i < red_tiles.size() - 1; i++) {
    for (size_t j = i + 1; j < red_tiles.size(); j++) {
      auto area = rectangle_area(red_tiles[i], red_tiles[j]);
      if (area > max_area)
        max_area = area;
    }
  }
  std::cout << "Part 1: " << max_area << std::endl;

  // Part 2:
  // BOUNDARY
  std::vector<Edge> polygon_edges;

  for (size_t i = 0; i < red_tiles.size(); i++) {
    if (i == red_tiles.size() - 1) {
      polygon_edges.push_back({red_tiles[i], red_tiles[0]}); // wrap around
    } else {
      polygon_edges.push_back({red_tiles[i], red_tiles[i + 1]});
    }
  }

  polygon main_poly;
  for (const auto &edge : polygon_edges) {
    boost::geometry::append(main_poly.outer(),
                            point(edge.start.x, edge.start.y));
  }
  boost::geometry::correct(main_poly);

  // RECORD AREAS OF RECTANGLE WITH EDGES
  std::vector<RectangleInfo> all_rectangle_info;
  for (size_t i = 0; i < red_tiles.size() - 1; i++) {
    for (size_t j = i + 1; j < red_tiles.size(); j++) {
      auto area = rectangle_area(red_tiles[i], red_tiles[j]);
      auto edges = rectangle_edges(red_tiles[i], red_tiles[j]);
      all_rectangle_info.push_back({area, {edges}});
    }
  }
  // SORT AREAS
  std::sort(all_rectangle_info.begin(), all_rectangle_info.end(),
            [](const RectangleInfo &a, const RectangleInfo &b) {
              return a.area > b.area; // decreasing order
            });

  // CHECK VALIDITY
  for (const auto &rect : all_rectangle_info) {
    polygon rect_poly;
    boost::geometry::append(
        rect_poly.outer(), point(rect.edges[0].start.x, rect.edges[0].start.y));
    boost::geometry::append(
        rect_poly.outer(), point(rect.edges[1].start.x, rect.edges[1].start.y));
    boost::geometry::append(
        rect_poly.outer(), point(rect.edges[2].start.x, rect.edges[2].start.y));
    boost::geometry::append(
        rect_poly.outer(), point(rect.edges[3].start.x, rect.edges[3].start.y));
    boost::geometry::correct(rect_poly);
    if (boost::geometry::within(rect_poly, main_poly)) {
      std::cout << "Part 2: " << rect.area << std::endl;
      break;
    }
  }

  return 0;
}
