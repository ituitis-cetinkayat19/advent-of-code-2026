#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map> 
#include <unordered_set> 
#include <sstream>
#include <cmath>
#include <algorithm>
#include <vector>
using namespace std;

/*
neighbors:
2 3 3 3 2
3 4 4 4 3
3 4 4 4 3
3 4 4 4 3
2 3 3 3 2

degrees:
1 1 1
1 2 1
1 1 1

1 1 1 1 1
1 2 2 2 1
1 2 3 2 1
1 2 2 2 1
1 1 1 1 1

1 1 1 1 1 1 1
1 2 2 2 2 2 1
1 2 3 3 3 2 1
1 2 3 4 3 2 1
1 2 3 3 3 2 1
1 2 2 2 2 2 1
1 1 1 1 1 1 1

9 -> 2
25 -> 3
49 -> 4

(sqrt(val) / 2) + 1
3 -> 2
5 -> 3
7 -> 4

value 2 or 3 = degree 1
if degree not assigned and has a neighbor of degree x-1 = degree x
*/

class Node {
  public:
    unordered_set<int> neighbors;
    int degree;

    Node(const unordered_set<int>& neighbors) : neighbors(neighbors), degree(0) {}
    Node(): degree(0) {}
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

bool hasNeighborWithDegree(unordered_map<int, Node>& nodeMap, const unordered_set<int>& neighbors, const int degree) {
  return any_of(neighbors.begin(), neighbors.end(), [&nodeMap, degree](const int neighbor) {
    return nodeMap[neighbor].degree == degree;
  });
}

vector<int> updateDegrees(unordered_map<int, Node>& nodeMap, const int curDegree) {
  vector<int> result;
  if (curDegree == 1) {
    for (auto& [key, value] : nodeMap) {
      int neighborCount = value.neighbors.size();
      if (neighborCount <= 3) {
        value.degree = curDegree;
        result.push_back(key);
      }
    }
  } else {
    for (auto& [key, value] : nodeMap) {
      if (value.degree == 0 && hasNeighborWithDegree(nodeMap, value.neighbors, curDegree - 1)) {
        value.degree = curDegree;
        result.push_back(key);
      }
    }
  }
  return result;
}

int calculateResult(unordered_map<int, Node>& nodeMap) {
  vector<int> lastUpdated;
  int lastDegree = sqrt(nodeMap.size()) / 2 + 1;
  for (int curDegree = 1; curDegree <= lastDegree; curDegree++) {
    lastUpdated = updateDegrees(nodeMap, curDegree);
  }
  return lastUpdated.size() == 1 ? lastUpdated[0] : -1;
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