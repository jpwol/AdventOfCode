#include <iostream>
#include <fstream>
#include <string>

int main() {
  std::ifstream input("input");

  std::string seq("roygbv");
  int len = seq.length();

  int pos = 0;
  int distance = 0;
  char c = 0;
  while (input >> c) {
    int target = seq.find(c);
    int dist = (target - pos + len) % len;
    if (dist == 0) dist = len;
    pos = target;

    distance += dist;
  }

  std::cout << distance << '\n';
}
