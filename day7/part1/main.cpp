#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <unordered_map>
#include <vector>
using namespace std;

enum InputType {
  FROM,
  BETWEEN
};

class Input {
  public:
    InputType type;
    pair<int, int> fromCoordinates;
    string fromLocation;
    pair<string, string> betweenLocations;

    Input() {}
    Input(const InputType type, const pair<int, int>& fromCoordinates, const string& fromLocation) : type(type), fromCoordinates(fromCoordinates), fromLocation(fromLocation) {}
    Input(const InputType type, const pair<string, string>& betweenLocations) : type(type), betweenLocations(betweenLocations) {}
    pair<int, int> findInputCoordinates(unordered_map<string, pair<int, int>>& locationCords, unordered_map<string, vector<Input>>& inputMap, const string& target) const;
};

pair<int, int> findCoordinates(unordered_map<string, pair<int, int>>& locationCords, unordered_map<string, vector<Input>>& inputMap, const string& target) {
  if (locationCords.find(target) != locationCords.end()) return locationCords[target];
  for (const Input& input : inputMap[target]) {
    return input.findInputCoordinates(locationCords, inputMap, target);
  }
  return {-1, -1};
}

pair<int, int> Input::findInputCoordinates(unordered_map<string, pair<int, int>>& locationCords, unordered_map<string, vector<Input>>& inputMap, const string& target) const {
  pair<int, int> result;
  if (type == FROM) {
    pair<int, int> fromLocationCords = findCoordinates(locationCords, inputMap, fromLocation);
    result = {fromLocationCords.first + fromCoordinates.first, fromLocationCords.second + fromCoordinates.second};
  } else {
    pair<int, int> firstCords = findCoordinates(locationCords, inputMap, betweenLocations.first);
    pair<int, int> secondCords = findCoordinates(locationCords, inputMap, betweenLocations.second);
    result = {(firstCords.first + secondCords.first) / 2, (firstCords.second + secondCords.second) / 2};
  }
  locationCords[target] = result;
  return result;
}

pair<int, int> calculateResult(unordered_map<string, pair<int, int>>& locationCords, unordered_map<string, vector<Input>>& inputMap) {
  return findCoordinates(locationCords, inputMap, "SHOVEL");
}

pair<int, int> getCoordinatesFromString(const string& coordinates) {
  int commaIndex = coordinates.find(',');
  return {stoi(coordinates.substr(0, commaIndex)), stoi(coordinates.substr(commaIndex + 1))};
}

void readWords(stringstream& ss, const int count, string& word) {
  for (int i = 0; i < count; i++) {
    ss >> word;
  }
}

int main() {
  string lineText;
  ifstream InputFile("test-input.txt");
  unordered_map<string, pair<int, int>> locationCords;
  unordered_map<string, vector<Input>> inputMap;
  while (getline(InputFile, lineText)) {
    string location;
    stringstream ss(lineText);
    ss >> location;
    string word;
    if (lineText.find("at") != string::npos) {
      readWords(ss, 3, word);
      pair<int, int> coordinates = getCoordinatesFromString(word);
      locationCords[location] = coordinates;
    } else if (lineText.find("from") != string::npos) {
      readWords(ss, 2, word);
      pair<int, int> coordinates = getCoordinatesFromString(word);
      readWords(ss, 2, word);
      inputMap[location].push_back(Input(FROM, coordinates, word));
    } else if (lineText.find("between") != string::npos) {
      readWords(ss, 2, word);
      string first, second;
      ss >> first;
      readWords(ss, 1, word);
      ss >> second;
      inputMap[location].push_back(Input(BETWEEN, {first, second}));
    }
  }
  pair<int, int> result = calculateResult(locationCords, inputMap);
  cout << "Result: " << result.first << "," << result.second;
  return 0;
}