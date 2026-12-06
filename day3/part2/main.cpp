#include <iostream>
#include <fstream>
#include <string>
#include <vector>
using namespace std;

bool isSquare(const vector<string>& map, const int i, const int j, const int x, const int y) {
  int hDiff = y - j;
  int vDiff = x - i;
  if (x + hDiff >= map.size() || y - vDiff < 0 || i + hDiff >= map.size() || j - vDiff < 0) return false;
  return map[x + hDiff][y - vDiff] == '#' && map[i + hDiff][j - vDiff] == '#';
}

int calculateResult(const vector<string>& map) {
  int result = 0;
  for (int i = 0; i < map.size(); i++) {
    for (int j = 0; j < map[i].size(); j++) {
      if (map[i][j] != '#') continue;
      for (int x = i; x < map.size(); x++) {
        for (int y = j + 1; y < map[x].size(); y++) {
          if (map[x][y] != '#') continue;
          if (isSquare(map, i, j, x, y)) result++;
        }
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