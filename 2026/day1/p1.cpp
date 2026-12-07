#include <algorithm>
#include <iostream>
#include <string>
#include <unordered_map>
#include <fstream>
#include <vector>

int main() {
  std::unordered_map<int, int> mp;

  std::ifstream input("input");

  std::string line;

  while (std::getline(input, line)) {
    int n = std::stoi(line);

    mp[n] = mp[n] + 1;
  }

  std::vector<std::pair<int, int>> sorted(mp.begin(), mp.end());
  std::sort(sorted.begin(), sorted.end(), 
      [](const auto& a, const auto& b) {
      return a.second > b.second;
      });

  int product = sorted[0].first * sorted[1].first * sorted[2].first;
  std::cout << product << '\n';
}
