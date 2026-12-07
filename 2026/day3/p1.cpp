#include <fstream>
#include <iostream>
#include <string>
#include <vector>

int countsquares(int x, int y, const std::vector<std::string>& input) {
  int c = 0;
  for (int w = 1; w + x < input[y].size(); w++) {
    if (y + w >= input.size()) break;

    if (input[y][x + w] == '#' && input [y + w][x] == '#' && input[y + w][x + w] == '#') {
      c++; 
    }
  }
  return c;
}

int main() {
  std::ifstream file("input");
  std::vector<std::string> input;

  std::string line;
  while (std::getline(file, line)) {
    input.push_back(line);
  }

  int count = 0;
  for (int y = 0; y < input.size(); y++) {
    for (int x = 0; x < input[y].size(); x++) {
      if (input[y][x] == '#') {
        count += countsquares(x, y, input);
      }
    }
  }

  std::cout << count << '\n';
}
