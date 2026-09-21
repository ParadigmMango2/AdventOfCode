#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#include <scn/scan.h>


using Report = std::vector<int>;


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


std::vector<Report> ParsePart1() {
  std::vector<std::string> lines = ParseLines();

  std::vector<Report> reports;
  reports.reserve(lines.size());

  for (std::string& line : lines) {
    Report report;
    auto input = scn::ranges::subrange{line};

    while (auto result = scn::scan<int>(input, "{}")) {
      report.push_back(result->value());
      input = result->range();
    }

    reports.emplace_back(report);
  }

  return reports;
}


void Part1() {
  std::vector<Report> reports = ParsePart1();

  long safe_count = 0;

  for (Report& report : reports) {
    if (report.size() < 2) {
      safe_count++;
    } else {
      int prev = report[0];
      int next = report[1];

      if (prev < next) { // increasing
        bool safe = true;
        for (int i = 0; i < report.size() - 1 && safe; i++) {
          int diff = report[i + 1] - report[i];
          if (diff > 3 || diff < 1)
            safe = false;
        }
        if (safe) safe_count++;
      } else if (prev > next) { // decreasing
        bool safe = true;
        for (int i = 0; i < report.size() - 1 && safe; i++) {
          int diff = report[i] - report[i+1];
          if (diff > 3 || diff < 1)
            safe = false;
        }
        if (safe) safe_count++;
      }
    }
  }

  std::cout << "Part 1: " << safe_count << std::endl;
}


void Part2() {
  std::vector<Report> reports = ParsePart1();

  long safe_count = 0;

  for (Report& report : reports) {
    if (report.size() < 3) {
      safe_count++;
    } else {
      bool safe_found = false;
      int idx_to_remove = 0;

      while (!safe_found && idx_to_remove < report.size()) {
        Report report_backup = report;
        report.erase(report.begin() + idx_to_remove);

        int prev = report[0];
        int next = report[1];

        if (prev < next) { // increasing
          bool safe = true;
          for (int i = 0; i < report.size() - 1 && safe; i++) {
            int diff = report[i + 1] - report[i];
            if (diff > 3 || diff < 1)
              safe = false;
          }
          if (safe) {
            safe_count++;
            safe_found = true;
          }
        } else if (prev > next) { // decreasing
          bool safe = true;
          for (int i = 0; i < report.size() - 1 && safe; i++) {
            int diff = report[i] - report[i+1];
            if (diff > 3 || diff < 1)
              safe = false;
          }
          if (safe) {
            safe_count++;
            safe_found = true;
          }
        }

        idx_to_remove++;
        report = report_backup;
      }
    }
  }

  std::cout << "Part 2: " << safe_count << std::endl;
}


int main() {
  Part1();
  Part2();

  return 0;
}
