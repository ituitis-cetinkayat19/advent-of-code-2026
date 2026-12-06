#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <vector>
#include <algorithm>
using namespace std;

void addValue(map<int, int>& valueCounts, const int value) {
  if (valueCounts.find(value) != valueCounts.end()) {
    valueCounts[value]++;
  } else {
    valueCounts[value] = 1;
  }
}

int multiplyAll(const map<int, int>& valueCounts) {
  int result = 1;
  for (const auto& [_, value] : valueCounts) {
    result *= value;
  }
  return result;
}

int calculateResult(const map<int, int>& valueCounts) {
  if (valueCounts.empty()) return 0;
  if (valueCounts.size() <= 3) {
    return multiplyAll(valueCounts);
  }
  vector<pair<int, int>> mapVector;
  for (const auto& entry : valueCounts) {
    mapVector.push_back(entry);
  }
  sort(mapVector.begin(), mapVector.end(), [](const auto& a, const auto& b) {
    return a.second < b.second;
  });
  /*
  for (const auto& [key, value] : mapVector) {
    cout << key << ": " << value << "\n";
  }
  */
  return mapVector[0].first * mapVector[1].first * mapVector[2].first;
}

int main() {
  map<int, int> valueCounts;
  string lineText;
  ifstream InputFile("input.txt");
  while (getline(InputFile, lineText)) {
    int value = stoi(lineText);
    addValue(valueCounts, value);
  }
  cout << "Result: " << calculateResult(valueCounts);
  return 0;
}