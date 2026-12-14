#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <unordered_map>
#include <vector>
#include <memory>
using namespace std;

class Input {
  public:
    virtual pair<int, int> findInputCoordinates(unordered_map<string, pair<int, int>>& locationCords, unordered_map<string, vector<unique_ptr<Input>>>& inputMap, const string& target) const = 0;
    virtual ~Input() = default;
};

class From : public Input {
  public:
    pair<int, int> coordinates;
    string location;

    From(const pair<int, int>& coordinates, const string& location) : coordinates(coordinates), location(location) {}
    pair<int, int> findInputCoordinates(unordered_map<string, pair<int, int>>& locationCords, unordered_map<string, vector<unique_ptr<Input>>>& inputMap, const string& target) const;
};

class Between : public Input {
  public:
    pair<string, string> locations;

    Between(const pair<string, string>& locations) : locations(locations) {}
    pair<int, int> findInputCoordinates(unordered_map<string, pair<int, int>>& locationCords, unordered_map<string, vector<unique_ptr<Input>>>& inputMap, const string& target) const;
};

pair<int, int> findCoordinates(unordered_map<string, pair<int, int>>& locationCords, unordered_map<string, vector<unique_ptr<Input>>>& inputMap, const string& target) {
  if (locationCords.find(target) != locationCords.end()) return locationCords[target];
  for (const unique_ptr<Input>& input : inputMap[target]) {
    return input->findInputCoordinates(locationCords, inputMap, target);
  }
  return {-1, -1};
}

pair<int, int> From::findInputCoordinates(unordered_map<string, pair<int, int>>& locationCords, unordered_map<string, vector<unique_ptr<Input>>>& inputMap, const string& target) const {
  pair<int, int> fromLocationCords = findCoordinates(locationCords, inputMap, location);
  pair<int, int> result = {fromLocationCords.first + coordinates.first, fromLocationCords.second + coordinates.second};
  locationCords[target] = result;
  return result;
}

pair<int, int> Between::findInputCoordinates(unordered_map<string, pair<int, int>>& locationCords, unordered_map<string, vector<unique_ptr<Input>>>& inputMap, const string& target) const {
  pair<int, int> firstCords = findCoordinates(locationCords, inputMap, locations.first);
  pair<int, int> secondCords = findCoordinates(locationCords, inputMap, locations.second);
  pair<int, int> result = {(firstCords.first + secondCords.first) / 2, (firstCords.second + secondCords.second) / 2};
  locationCords[target] = result;
  return result;
}

pair<int, int> calculateResult(unordered_map<string, pair<int, int>>& locationCords, unordered_map<string, vector<unique_ptr<Input>>>& inputMap) {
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
  ifstream InputFile("input.txt");
  unordered_map<string, pair<int, int>> locationCords;
  unordered_map<string, vector<unique_ptr<Input>>> inputMap;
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
      inputMap[location].push_back(make_unique<From>(coordinates, word));
    } else if (lineText.find("between") != string::npos) {
      readWords(ss, 2, word);
      string first, second;
      ss >> first;
      readWords(ss, 1, word);
      ss >> second;
      inputMap[location].push_back(make_unique<Between>(make_pair(first, second)));
    }
  }
  pair<int, int> result = calculateResult(locationCords, inputMap);
  cout << "Result: " << result.first << "," << result.second;
  return 0;
}