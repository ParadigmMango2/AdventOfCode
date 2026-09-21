#include <fstream>
#include <iostream>
#include <regex>
#include <string>
#include <utility>
#include <vector>

#include <scn/scan.h>


std::vector<std::string> ParseLines() {
  std::ifstream file("input/real.txt");
  std::vector<std::string> lines;

  std::string line;
  while (std::getline(file, line)) {
    lines.push_back(line);
  }

  file.close();

  return lines;
}


std::vector<std::pair<int, int>> ParsePart1() {
  auto lines = ParseLines();
  std::vector<std::pair<int, int>> mul_pairs;

  for (std::string& line : lines) {
    std::regex mul_pattern("mul\\((\\d{1,3}),(\\d{1,3})\\)");
    std::smatch matches;

    auto pos = line.cbegin();
    auto end = line.cend();

    while (std::regex_search(pos, end, matches, mul_pattern)) {
      mul_pairs.emplace_back(std::stoi(matches[1]), std::stoi(matches[2]));
      pos = matches.suffix().first;
    }
  }

  return mul_pairs;
}

void Part1() {
  auto mul_pairs = ParsePart1();

  long total = 0;
  for (auto mul_pair : mul_pairs) {
    total += mul_pair.first * mul_pair.second;
  }

  std::cout << "Part 1: " << total << std::endl;
}


void Part2() {
  auto lines = ParseLines();

  std::string every_line;
  for (const std::string& line : lines) {
    every_line += line;
  }

  // build valid sections
  std::vector<std::string> valid_sections;

  auto pos = every_line.cbegin();
  auto end = every_line.cend();

  while (pos != end) {
    std::regex do_pattern("do\\(\\)");
    std::regex dont_pattern("don't\\(\\)");
    std::smatch matches;

    auto prev_pos = pos;
    if (std::regex_search(pos, end, matches, dont_pattern)) {
      pos = matches.suffix().first;
      valid_sections.emplace_back(prev_pos, matches.prefix().second); // build substring in place using iterators

      if (std::regex_search(pos, end, matches, do_pattern)) {
        pos = matches.suffix().first;
      } else {
        pos = end;
      }
    } else {
      valid_sections.emplace_back(prev_pos, end); // build substring in place using iterators
      pos = end;
    }
  }

  // parse valid sections
  std::vector<std::pair<int, int>> mul_pairs;

  for (std::string& section : valid_sections) {
    std::regex mul_pattern("mul\\((\\d{1,3}),(\\d{1,3})\\)");
    std::smatch matches;

    auto pos = section.cbegin();
    auto end = section.cend();

    while (std::regex_search(pos, end, matches, mul_pattern)) {
      mul_pairs.emplace_back(std::stoi(matches[1]), std::stoi(matches[2]));
      pos = matches.suffix().first;
    }
  }

  // calculate mul values

  long total = 0;
  for (auto mul_pair : mul_pairs) {
    total += mul_pair.first * mul_pair.second;
  }

  std::cout << "Part 2: " << total << std::endl;
}


int main() {
  Part1();
  Part2();

  return 0;
}
