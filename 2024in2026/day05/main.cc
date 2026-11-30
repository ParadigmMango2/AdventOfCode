#include <fstream>
#include <iostream>
#include <regex>
#include <string>
#include <vector>

#include <scn/scan.h>


class Rule {
 public:
  Rule(const int& former, const int& latter) : former(former), latter(latter) {}

  int GetFormer() const {
    return former;
  }
  int GetLatter() const {
    return former;
  }

 private:
  int former;
  int latter;
};


std::vector<std::string> ParsePart1() {
  std::ifstream file("input/test-1.txt");
  std::vector<Rule> rules;
  std::vector<std::string> updates;

  std::string line;
  while (std::getline(file, line) && !line.empty()) {
    std::regex mul_pattern(R"(\d{2}\|\d{2})");
    std::smatch matches;

    auto pos = line.cbegin();
    auto end = line.cend();

    if (std::regex_search(pos, end, matches, mul_pattern)) {
      rules.emplace_back(std::stoi(matches[1]), std::stoi(matches[2]));
    }
  }

  while (std::getline(file, line)) {
    updates.push_back(line);
  }

  file.close();

  return updates;
}


void Part1() {
  auto input = ParsePart1();

  std::cout << "Part 1: " << -1 << std::endl;
}


void Part2() {
  std::cout << "Part 2: " << -1 << std::endl;
}


int main() {
  Part1();
  // Part2();

  return 0;
}
