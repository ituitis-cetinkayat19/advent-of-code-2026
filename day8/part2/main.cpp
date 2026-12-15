#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <unordered_map>
#include <cmath>
using namespace std;

// if length of seed is 5
// step = 0, Index 5-5 is Index 0-0
// step = 1, Index 6-7 is Index 2-1
// step = 2, Index 8-10 is Index 4-2
// step = 3, Index 11-14 is Index 6-3
// step = 4, Index 15-19 is Index 8-4
// step = n, startIndex.first = 5 + (n * (n + 1) / 2), startIndex.second = 5 + n + (n * (n + 1) / 2)
// endIndex.first = 2n, endIndex.second = n

// example: which step was 15 added
// 15 - length = 10
// (n^2 + n) / 2 = 10
// n^2 + n - 20 = 0
// roots are (n-4) and (n+5) therefore result is 4
// a = 1, b = 1, c = - 2 * 10
// delta = b^2 - 4 * a * c = 1 - 4 * -20 = 1 + 4 * 20 = 81
// positive root (result) = -b + sqrt(delta) / 2a = -1 + 9 / 2 = 4
// check which index step starts at -> 5 + 4 * 5 / 2 = 15
// 15 - 15 = 0 therefore its the 0th index of result indices which is 8 of 8-4 for 4th step
// repeat with 8

enum LineType {
  SEED,
  START,
  LENGTH
};

void readWords(stringstream& ss, const int count, string& word) {
  for (int i = 0; i < count; i++) {
    ss >> word;
  }
}

char getCharAtIndex(const string& seed, const long long& index, unordered_map<long long, char>& foundMap) {
  if (index < seed.length()) return seed[index];
  if (foundMap.find(index) != foundMap.end()) return foundMap[index];
  long long searchIndex = index - seed.length();
  long long c = -2 * searchIndex;
  long long delta = 1 - 4 * c;
  long long addedStep = (sqrt(delta) -1) / 2;
  long long stepStartsAt = seed.length() + addedStep * (addedStep + 1) / 2;
  long long withinStepIndex = index - stepStartsAt;
  char result = getCharAtIndex(seed, 2 * addedStep - withinStepIndex, foundMap);
  foundMap[index] = result;
  return result;
}

string calculateResult(const string& seed, const long long& start, const int length) {
  unordered_map<long long, char> foundMap;
  string result;
  for (int i = 0; i < length; i++) {
    result += getCharAtIndex(seed, start + i - 1, foundMap);
  }
  return result;
}

int main() {
  string lineText;
  string word;
  ifstream InputFile("input.txt");
  string seed;
  long long start;
  int length;
  for (int i = 0; i < 3; i++) {
    getline(InputFile, lineText);
    stringstream ss(lineText);
    if (i == SEED) {
      readWords(ss, 2, word);
      seed = word;
    } else if (i == START) {
      readWords(ss, 3, word);
      start = stoll(word);
    } else {
      readWords(ss, 3, word);
      length = stoi(word);
    }
  }

  cout << "Result: " << calculateResult(seed, start + 100000000000000, length);
  return 0;
}