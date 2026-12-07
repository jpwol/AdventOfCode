#include <algorithm>
#include <iostream>
#include <fstream>
#include <string>

void trim_end(std::string& s, char c) {
  size_t last = s.find_last_not_of(c);

  if (last != std::string::npos) {
    s.erase(last + 1);
  } else {
    s.clear();
  }
}

bool fits(const std::string& s, int k) {
  for (int n = 0; n < k; n++) {
    char expected = '?';
    for (int i = n; i < s.length(); i += k) {
      if (s[i] == '?') continue;
      if (expected == '?') { 
        expected = s[i]; 
      } else if (s[i] != expected) {
        return false;
      }
    }
  }
  return true;
}

int instructionCount(std::string line) {
  std::string pattern;
  int unique = 0;

  for (const auto& c : line) {
    if (c == '?' && pattern.length() == 0) continue;
    if (c != '?' && pattern.find(c) == std::string::npos) unique++;
    pattern += c; 
  }

  if (unique <= 1) return 1;

  trim_end(pattern, '?');

  int count = pattern.length();
  for (int k = std::max(1, unique); k <= pattern.length(); k++) {
    if (fits(pattern, k)) {
      count = k;
      break;
    } 
  }

  return count;
}

int main() {
  std::ifstream input("input");
  std::string line;
  std::string barcode;


  int total = 0;
  while (input >> line) {
    // cumulate all lines into one
    barcode += line;
  }

  std::cout << instructionCount(barcode) << '\n';
}
