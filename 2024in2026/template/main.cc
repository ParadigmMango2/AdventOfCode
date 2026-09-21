#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#include <scn/scan.h>


std::vector<std::string> ParsePart1() {
  std::ifstream file("input/test-1.txt");
  std::vector<std::string> lines;

  std::string line;
  while (std::getline(file, line)) {
    lines.push_back(line);
  }

  file.close();

  return lines;
}


void Part1() {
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
