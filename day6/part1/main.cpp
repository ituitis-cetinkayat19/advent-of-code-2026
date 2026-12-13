#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map> 
#include <unordered_set> 
#include <sstream>
#include <cmath>
#include <vector>
using namespace std;

class Node {
  public:
    unordered_set<int> neighbors;

    Node(const unordered_set<int>& neighbors) : neighbors(neighbors) {}
    Node() {}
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

vector<int> findUnseenNeighbors(unordered_map<int, Node>& nodeMap, const int cur, unordered_set<int>& seenNeighbors) {
  vector<int> result;
  for (const int n : nodeMap[cur].neighbors) {
    if (seenNeighbors.find(n) == seenNeighbors.end()) {
      result.push_back(n);
      seenNeighbors.insert(n);
    }
  }
  return result;
}

int getCommonNeighbor(unordered_map<int, Node>& nodeMap, vector<int>& neighbors, unordered_set<int>& seenNeighbors) {
  if (neighbors.size() != 2) return -1;
  for (const int n : nodeMap[neighbors[0]].neighbors) {
    unordered_set<int> otherNeighbors = nodeMap[neighbors[1]].neighbors;
    if (seenNeighbors.find(n) == seenNeighbors.end() && otherNeighbors.find(n) != otherNeighbors.end())
      return n;
  }
  return -1;
}

int calculateResult(unordered_map<int, Node>& nodeMap) {
  int cur = findACorner(nodeMap);
  int lastDegree = sqrt(nodeMap.size()) / 2;
  unordered_set<int> seenNeighbors = {cur};
  for (int i = 0; i < lastDegree; i++) {
    vector<int> newNeighbors = findUnseenNeighbors(nodeMap, cur, seenNeighbors);
    cur = getCommonNeighbor(nodeMap, newNeighbors, seenNeighbors);
    seenNeighbors.insert(cur);
  }
  return cur;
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
  cout << "Result: " << calculateResult(nodeMap);
  return 0;
}