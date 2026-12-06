#include <iostream>
#include <fstream>
#include <string>
#include <vector>
using namespace std;

bool isSquare(const vector<string>& map, const int i, const int j, const int u) {
  int lineLength = u - j;
  if (i + lineLength >= map.size()) return false;
  return map[i + lineLength][j] == '#' && map[i + lineLength][u] == '#';
}

int calculateResult(const vector<string>& map) {
  int result = 0;
  for (int i = 0; i < map.size(); i++) {
    for (int j = 0; j < map[i].size(); j++) {
      if (map[i][j] != '#') continue;
      for (int u = j + 1; u < map[i].size(); u++) {
        if (map[i][u] != '#') continue;
        if (isSquare(map, i, j, u)) result++;
      }
    }
  }
  return result;
}

int main() {
  vector<string> map;
  string lineText;
  ifstream InputFile("input.txt");
  while (getline(InputFile, lineText)) {
    map.push_back(lineText);
  }
  cout << "Result: " << calculateResult(map);
  return 0;
}