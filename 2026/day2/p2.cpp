#include <algorithm>
#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>


// roygbv -> rvbgyo
bool sortstring(const char& a, const char& b) {
  static const std::unordered_map<char, int> precidence {
    {'r', 5},
    {'v', 4},
    {'b', 3},
    {'g', 2},
    {'y', 1},
    {'o', 0}
  };
  return precidence.at(a) > precidence.at(b);
}

int main() {
  std::ifstream file("input");
  std::string input;
  file >> input;

  std::sort(input.begin(), input.end(), sortstring);

  std::string seq("roygbv");
  int len = seq.length();

  int pos = 0;
  int distance = 0;
  int idx = 0;
  for (char c : input) {
    int target = seq.find(c);
    int dist = (target - pos + len) % len;
    if (dist == 0) dist = len;
    pos = target;

    distance += dist;
  }

  std::cout << distance << '\n';
}
