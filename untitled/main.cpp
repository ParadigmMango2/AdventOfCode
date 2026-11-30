#include <algorithm>
#include <iostream>
#include <unordered_map>

void StringIter() {
  std::string input;
  std::getline(std::cin, input);

  std::cout << input << std::endl;

  auto begin = input.begin();
  auto end = input.end();
  --end; // leave the terminating character alone
  while (begin < end) {
    const char temp = *begin;
    *begin = *end;
    *end = temp;

    ++begin;
    --end;
  }
  std::cout << input << std::endl;

  std::reverse(input.begin(), input.end());
  std::cout << input << std::endl;
}

void TwoSum() {
  int tgt = 15;
  int arr[] = {2, 7, 11, 15, 4, 9};
  std::unordered_map<int, bool> existence_map;

  for (const int& i : arr) {
    existence_map[i] = true;
  }

  bool found = false;
  for (const int& i : arr) {
    int remainder = tgt - i;
    if (existence_map.contains(remainder)) {
      found = true;
      break;
    }
  }

  std::cout << found << std::endl;
}

int main() {
  TwoSum();

  return 0;
}
