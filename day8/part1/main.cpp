#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <algorithm>
using namespace std;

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

string calculateResult(const string& seed, const int start, const int length) {
  string result = seed;
  int index = 0;
  while (result.length() < start + length) {
    string append = result.substr(index, index + 1);
    reverse(append.begin(), append.end());
    result += append;
    index++;
  }
  return result.substr(start - 1, length);
}

int main() {
  string lineText;
  string word;
  ifstream InputFile("input.txt");
  string seed;
  int start;
  int length;
  for (int i = 0; i < 3; i++) {
    getline(InputFile, lineText);
    stringstream ss(lineText);
    if (i == SEED) {
      readWords(ss, 2, word);
      seed = word;
    } else if (i == START) {
      readWords(ss, 3, word);
      start = stoi(word);
    } else {
      readWords(ss, 3, word);
      length = stoi(word);
    }
  }

  cout << "Result: " << calculateResult(seed, start, length);
  return 0;
}