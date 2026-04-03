#include <fstream>
#include <iostream>
#include <ostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

struct Tree {
  int id;
  long area;
  std::vector<int> gifts;
};

std::pair<std::unordered_map<int, long>, std::vector<Tree>> read_input() {
  // std::ifstream file("test.txt");
  std::ifstream file("input.txt");
  std::string line;

  // shape id, shape area
  std::unordered_map<int, long> giftAreas;

  std::vector<Tree> trees;
  int treeCounter = 1;

  while (std::getline(file, line)) {

    std::stringstream ss(line);

    int shapeID, width, height;
    char colon, x;
    // areas
    if (ss >> shapeID >> colon && colon == ':') {
      long shapeArea = 0;

      for (int i = 0; i < 3; i++) {
        std::string shapeLine;
        std::getline(file, shapeLine);

        // count shape area
        for (char c : shapeLine) {
          if (c == '#') {
            shapeArea++;
          }
        }
      }

      giftAreas[shapeID] = shapeArea;
      // std::cout << shapeID << ": " << shapeArea << std::endl;

    } else {
      // need to reset the string stream because the first part before the
      // semicolon already got consumed above
      ss.clear();
      ss.seekg(0);

      if (ss >> width >> x >> height >> colon && x == 'x' && colon == ':') {

        long treeArea = width * height;

        std::vector<int> requiredGifts;
        int giftNumber;
        while (ss >> giftNumber) {
          requiredGifts.push_back(giftNumber);
        }

        trees.push_back({treeCounter, treeArea, requiredGifts});
        treeCounter++;
      }
    }
  }

  return {giftAreas, trees};
}

int main(int argc, char *argv[]) {

  auto [shapes, requirements] = read_input();

  long sucessfulFitsCounter = 0;

  for (auto tree : requirements) {
    // std::cout << "ID: " << tree.id << "Area: " << tree.area << std::endl;
    long areaRequired = 0;
    for (size_t i = 0; i < tree.gifts.size(); i++) {
      areaRequired += shapes[i] * tree.gifts[i];
    }
    // std::cout << "Required area " << areaRequired
    //           << " |  Tree area: " << tree.area << std::endl;
    if (areaRequired <= tree.area) {
      // std::cout << "All gifts can fit under tree " << tree.id << "\n";
      sucessfulFitsCounter++;
    } else {
      // std::cout << "Not all gifts can fit under tree " << tree.id << "\n";
    }
  }

  std::cout << sucessfulFitsCounter << std::endl;

  return 0;
}
