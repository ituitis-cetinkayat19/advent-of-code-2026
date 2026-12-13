#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map> 
#include <unordered_set> 
#include <sstream>
#include <queue>
#include <vector>
#include <set>
using namespace std;

class Node {
  public:
    pair<int, int> coordinates = {-1, -1};
    unordered_set<int> neighbors;

    Node(const unordered_set<int>& neighbors) : neighbors(neighbors) {}
    Node() {}
};

enum Rotate {
  R_90,
  R_180,
  R_270
};

enum Mirror {
  HORIZONTAL,
  VERTICAL
};

void addToSetInMap(unordered_map<int, Node>& nodeMap, const int key, const int value) {
  if (nodeMap.find(key) != nodeMap.end()) {
    nodeMap[key].neighbors.insert(value);
  } else {
    nodeMap[key] = Node({value});
  }
}

void addNeighbor(unordered_map<int, Node>& nodeMap, const int val1, const int val2) {
  addToSetInMap(nodeMap, val1, val2);
  addToSetInMap(nodeMap, val2, val1);
}

int findACorner(const unordered_map<int, Node>& nodeMap) {
  for (const auto& [key, value] : nodeMap) {
    if (value.neighbors.size() == 2) return key;
  }
  return -1;
}

vector<pair<int, int>> getNeighborCoordinates(unordered_map<int, Node>& nodeMap, const int cur) {
  vector<pair<int, int>> result;
  for (const int n : nodeMap[cur].neighbors) {
    pair<int, int> nCoordinates = nodeMap[n].coordinates;
    if (nCoordinates.first == -1 || nCoordinates.second == -1) continue;
    result.push_back(nCoordinates);
  }
  return result;
}

pair<int, int> calculateCoordinates(unordered_map<int, Node>& nodeMap, const int cur, set<pair<int, int>>& visitedCoordinates) {
  if (visitedCoordinates.empty()) return {0, 0};
  vector<pair<int, int>> neighborCoordinates = getNeighborCoordinates(nodeMap, cur);
  if (neighborCoordinates.size() == 1) {
    pair<int, int> nCord = neighborCoordinates[0];
    if (nCord.first == 0 && visitedCoordinates.find({nCord.first, nCord.second + 1}) == visitedCoordinates.end()) return {nCord.first, nCord.second + 1};
    return {nCord.first + 1, nCord.second};
  }
  if (neighborCoordinates.size() == 2) {
    pair<int, int> n1Cord = neighborCoordinates[0];
    pair<int, int> n2Cord = neighborCoordinates[1];
    return {max(n1Cord.first, n2Cord.first), max(n1Cord.second, n2Cord.second)};
  }
  return {-1, -1};
}

void fillCoordinates(unordered_map<int, Node>& nodeMap, const int cur, unordered_set<int>& visited, set<pair<int, int>>& visitedCoordinates, queue<int>& visitQueue) {
  pair<int, int> curCoordinates = calculateCoordinates(nodeMap, cur, visitedCoordinates);
  nodeMap[cur].coordinates = curCoordinates;
  visitedCoordinates.insert(curCoordinates);
  for (const int n : nodeMap[cur].neighbors) {
    if (visited.find(n) == visited.end()) {
      visitQueue.push(n);
      visited.insert(n);
    }
  }
  if (visitQueue.empty()) return;
  int nextCur = visitQueue.front();
  visitQueue.pop();
  fillCoordinates(nodeMap, nextCur, visited, visitedCoordinates, visitQueue);
}

bool coordinatesMatch(unordered_map<int, Node>& nodeMap, const unordered_map<int, pair<int, int>>& requiredCoordinates) {
  for (const auto& [key, value] : requiredCoordinates) {
    if (nodeMap[key].coordinates.first != value.first || nodeMap[key].coordinates.second != value.second) return false;
  }
  return true;
}

void translateCoordinates(unordered_map<int, Node>& nodeMap, const pair<int, int>& translate) {
  for (auto& [_, value] : nodeMap) {
    value.coordinates = {value.coordinates.first + translate.first, value.coordinates.second + translate.second};
  }
}

void rotateCoordinates(unordered_map<int, Node>& nodeMap, const pair<int, int>& firstCord, const Rotate rotateType) {
  for (auto& [_, value] : nodeMap) {
    pair<int, int> distance = {value.coordinates.first - firstCord.first, value.coordinates.second - firstCord.second};
    if (rotateType == R_90) {
      value.coordinates = {firstCord.first - distance.second, firstCord.second + distance.first};
    } else if (rotateType == R_180) {
      value.coordinates = {firstCord.first - distance.first, firstCord.second - distance.second};
    } else {
      value.coordinates = {firstCord.first + distance.second, firstCord.second - distance.first};
    }
  }
}

void canRotate(unordered_map<int, Node>& nodeMap, const pair<int, int>& firstCord, const pair<int, int>& secondCord, const pair<int, int>& requiredSecondCord) {
  pair<int, int> distance = {secondCord.first - firstCord.first, secondCord.second - firstCord.second};
  if (firstCord.first - distance.second == requiredSecondCord.first && firstCord.second + distance.first == requiredSecondCord.second) {
    rotateCoordinates(nodeMap, firstCord, R_90);
    // first.x - distance.y, first.y + distance.x
  } else if (firstCord.first - distance.first == requiredSecondCord.first && firstCord.second - distance.second == requiredSecondCord.second) {
    rotateCoordinates(nodeMap, firstCord, R_180);
    // first.x - distance.x, first.y - distance.y
  } else if (firstCord.first + distance.second == requiredSecondCord.first && firstCord.second - distance.first == requiredSecondCord.second) {
    rotateCoordinates(nodeMap, firstCord, R_270);
    // first.x + distance.y, first.y - distance.x
  }
}

void mirrorCoordinates(unordered_map<int, Node>& nodeMap, const pair<int, int>& firstCord, const Mirror mirrorType) {
  for (auto& [_, value] : nodeMap) {
    if (mirrorType == HORIZONTAL) {
      int distance = value.coordinates.first - firstCord.first;
      value.coordinates.first -= 2 * distance;
    } else {
      int distance = value.coordinates.second - firstCord.second;
      value.coordinates.second -= 2 * distance; 
    }
  }
}

void canMirror(unordered_map<int, Node>& nodeMap, const pair<int, int>& firstCord, const pair<int, int>& secondCord, const pair<int, int>& thirdCord, unordered_map<int, pair<int, int>>& requiredCords) {
  int xDistanceSecond = secondCord.first - firstCord.first;
  int xDistanceThird = thirdCord.first - firstCord.first;
  if (secondCord.first - 2 * xDistanceSecond == requiredCords[2].first && thirdCord.first - 2 * xDistanceThird == requiredCords[3].first) {
    mirrorCoordinates(nodeMap, firstCord, HORIZONTAL);
  }

  int yDistanceSecond = secondCord.second - firstCord.second;
  int yDistanceThird = thirdCord.second - firstCord.second;
  if (secondCord.second - 2 * yDistanceSecond == requiredCords[2].second && thirdCord.second - 2 * yDistanceThird == requiredCords[3].second) {
    mirrorCoordinates(nodeMap, firstCord, VERTICAL);
  }
}

pair<int, int> calculateResult(unordered_map<int, Node>& nodeMap, const int target, unordered_map<int, pair<int, int>>& requiredCoordinates) {
  int cur = findACorner(nodeMap);
  unordered_set<int> visited = {cur};
  set<pair<int, int>> visitedCoordinates;
  queue<int> visitQueue;
  fillCoordinates(nodeMap, cur, visited, visitedCoordinates, visitQueue);

  if (coordinatesMatch(nodeMap, requiredCoordinates)) return nodeMap[target].coordinates;
  pair<int, int>& firstCord = nodeMap[1].coordinates;
  translateCoordinates(nodeMap, {requiredCoordinates[1].first - firstCord.first, requiredCoordinates[1].second - firstCord.second});

  if (coordinatesMatch(nodeMap, requiredCoordinates)) return nodeMap[target].coordinates;
  pair<int, int>& secondCord = nodeMap[2].coordinates;
  canRotate(nodeMap, firstCord, secondCord, requiredCoordinates[2]);

  if (coordinatesMatch(nodeMap, requiredCoordinates)) return nodeMap[target].coordinates;
  pair<int, int>& thirdCord = nodeMap[3].coordinates;
  canMirror(nodeMap, firstCord, secondCord, thirdCord, requiredCoordinates);

  return nodeMap[target].coordinates;
}

int main() {
  unordered_map<int, Node> nodeMap;
  string lineText;
  ifstream InputFile("input.txt");
  while (getline(InputFile, lineText)) {
    int dashIndex = lineText.find("-");
    string firstPart = lineText.substr(0, dashIndex);
    string secondPart = lineText.substr(dashIndex + 1);

    stringstream ss(secondPart);
    string secondPartValue;
    while (getline(ss, secondPartValue, ',')) {
      addNeighbor(nodeMap, stoi(firstPart), stoi(secondPartValue));
    }
  }
  unordered_map<int, pair<int, int>> requiredCoordinates = {{1, {47, 30}}, {2, {29, 59}}, {3, {56, 35}}};
  pair<int, int> result = calculateResult(nodeMap, 2026, requiredCoordinates);
  cout << "Result: " << result.first << "," << result.second;
  return 0;
}