#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#include <scn/scan.h>


std::vector<std::vector<char>> ParsePart1() {
  std::ifstream file("input/real.txt");
  std::vector<std::vector<char>> lines;

  std::string line;
  while (std::getline(file, line)) {
    std::vector<char> chars;
    for (char& c : line)
      chars.push_back(c);
    lines.push_back(chars);
  }

  file.close();

  return lines;
}


void Part1() {
  auto lines = ParsePart1();

  long total = 0;

  // count horizontal xmas
  for (std::vector<char>& line : lines) {
    for (int col = 0; col < line.size() - 3; ++col) {
      if (line[col] == 'X' && line[col + 1] == 'M' && line[col + 2] == 'A' && line[col + 3] == 'S') total++;
      if (line[col] == 'S' && line[col + 1] == 'A' && line[col + 2] == 'M' && line[col + 3] == 'X') total++;
    }
  }

  // count vertical xmas
  for (int row = 0; row < lines.size() - 3; ++row) {
    for (int col = 0; col < lines[0].size(); col++) {
      if (lines[row][col] == 'X' && lines[row + 1][col] == 'M' && lines[row + 2][col] == 'A' && lines[row + 3][col] == 'S') total++;
      if (lines[row][col] == 'S' && lines[row + 1][col] == 'A' && lines[row + 2][col] == 'M' && lines[row + 3][col] == 'X') total++;
    }
  }

  // count falling diagonal xmas
  for (int row = 0; row < lines.size() - 3; ++row) {
    for (int col = 0; col < lines[0].size() - 3; col++) {
      if (lines[row][col] == 'X' && lines[row + 1][col + 1] == 'M' && lines[row + 2][col + 2] == 'A' && lines[row + 3][col + 3] == 'S') total++;
      if (lines[row][col] == 'S' && lines[row + 1][col + 1] == 'A' && lines[row + 2][col + 2] == 'M' && lines[row + 3][col + 3] == 'X') total++;
    }
  }

  // count rising diagonal xmas
  for (int row = 0; row < lines.size() - 3; ++row) {
    for (int col = 0; col < lines[0].size() - 3; col++) {
      if (lines[row][col + 3] == 'X' && lines[row + 1][col + 2] == 'M' && lines[row + 2][col + 1] == 'A' && lines[row + 3][col] == 'S') total++;
      if (lines[row][col + 3] == 'S' && lines[row + 1][col + 2] == 'A' && lines[row + 2][col + 1] == 'M' && lines[row + 3][col] == 'X') total++;
    }
  }

  std::cout << "Part 1: " << total << std::endl;
}


void Part2() {
  auto lines = ParsePart1();

  long total = 0;

  for (int row = 0; row < lines.size() - 2; ++row) {
    for (int col = 0; col < lines[0].size() - 2; col++) {
      if (lines[row][col] == 'M' && lines[row][col + 2] == 'M'
          && lines[row + 1][col + 1] == 'A'
          && lines[row + 2][col] == 'S' && lines[row + 2][col + 2] == 'S')
        total++;
      if (lines[row][col] == 'S' && lines[row][col + 2] == 'M'
          && lines[row + 1][col + 1] == 'A'
          && lines[row + 2][col] == 'S' && lines[row + 2][col + 2] == 'M')
        total++;
      if (lines[row][col] == 'S' && lines[row][col + 2] == 'S'
          && lines[row + 1][col + 1] == 'A'
          && lines[row + 2][col] == 'M' && lines[row + 2][col + 2] == 'M')
        total++;
      if (lines[row][col] == 'M' && lines[row][col + 2] == 'S'
          && lines[row + 1][col + 1] == 'A'
          && lines[row + 2][col] == 'M' && lines[row + 2][col + 2] == 'S')
        total++;
    }
  }

  std::cout << "Part 2: " << total << std::endl;
}


int main() {
  Part1();
  Part2();

  return 0;
}
