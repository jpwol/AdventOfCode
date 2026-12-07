#include <iostream>
#include <fstream>
#include <numeric>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <functional>
#include <cctype>
#include <algorithm>

size_t get_op_count(const std::string& ops) {
  int count = 0;
  for (const auto& c : ops) {
    if (c == '[') count++; 
  }

  return count;
}

void parse_ops(const std::string& ops, std::vector<std::string>& v) {
  size_t i = 0;
  for (const auto& c : ops) {
    switch (c) {
      case ' ':
      case '[':
        continue;
      case ']':
        i++;
        continue;
      default:
        v[i] += c;
    }
  }   
}

std::unordered_map<std::string, std::function<int(int)>> generate_op_table(std::vector<std::string> ops) {
  std::unordered_map<std::string, std::function<int(int)>> op_table;
  for (const auto& s : ops) {
    if (s == "oct"){
      op_table[s] = [](int n) {
        int octal = 0;
        int place = 1;

        while (n > 0) {
          int remainder = n % 8;
          octal += remainder * place;
          n /= 8;
          place *= 10;
        }

        return octal;
      };
      continue;
    } 
    if (s == "bksp") {
      op_table[s] = [](int n) {return n / 10; };
      continue;
    }
    if (s.length() == 4 && s[1] == '-') {
      char old_d = s[0];
      char new_d = s[3];
      op_table[s] = [old_d, new_d](int n) {
        std::string s = std::to_string(n);
        std::replace(s.begin(), s.end(), old_d, new_d);
        return std::stoi(s);
      };
      continue;
    }
    if (s[0] == '*') {
      char number = s[1];
      op_table[s] = [number](int n){return n * (number - '0');};
      continue;
    }
    if (s[0] == '/') {
      char number = s[1];
      op_table[s] = [number](int n){return n / (number - '0');};
      continue;
    }
    if (std::isdigit(s[0]) && s.length() == 1) {
      int number = s[0] - '0';
      op_table[s] = [number](int n) {
        return n * 10 + number;
      };
      continue;
    }
  }


  return op_table;
}

int permute(const std::unordered_map<std::string, std::function<int(int)>>& ops) {
  std::unordered_set<int> distinct;   
  std::vector<long long> current_level = {0};

  while (!current_level.empty()) {
    std::vector<long long> next_level;

    for (long long val : current_level) {
      for (const auto& [op_name, op_fn] : ops) {
        long long next_val = op_fn(val);
        if (next_val > 9999) continue;

        if (distinct.insert(next_val).second) {
          next_level.push_back(next_val);
        }
      }
    }
    current_level = std::move(next_level);
  }

  return std::accumulate(distinct.begin(), distinct.end(), 0);
}

int main() {
  std::ifstream file("input");
  std::string s; 

  std::getline(file, s);

  size_t op_count = get_op_count(s);

  std::vector<std::string> op_strings(op_count);
  parse_ops(s, op_strings);
  
  std::unordered_map<std::string, std::function<int(int)>> op_table = generate_op_table(op_strings);

  std::cout << permute(op_table) << '\n';
}


