#include <fstream>
#include <iostream>
#include <string>
#include <vector>

int countsquares(const std::vector<std::string>& input) {
  int count = 0;
  for (int y = 0; y < input.size(); y++) {
    for (int x = 0; x < input[0].size(); x++) {
      if (input[y][x] == '#') {
        for (int r = y; r < input.size(); r++) {
          for (int c = x + 1; c < input[0].size(); c++) {
            if (input[r][c] == '#') {
              int dr = r - y;
              int dc = c - x;

              if (r+dc >= input.size() || y+dc > input.size() || c-dr < 0 || x-dr < 0) continue;

              if (input[r+dc][c-dr] == '#' && input[y+dc][x-dr] == '#')
                count++;
            }
          }
        }
      } 
    }
  }

  return count;
}

int main() {
  std::ifstream file("input");
  std::vector<std::string> input;

  std::string line;
  while (std::getline(file, line)) {
    input.push_back(line);
  }

  int count = countsquares(input);

  std::cout << count << '\n';
}
