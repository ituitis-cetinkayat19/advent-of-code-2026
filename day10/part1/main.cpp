#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <queue>
#include <set>
using namespace std;

class Labyrinth {
  public:
    vector<pair<int, int>> start;
    vector<pair<int, int>> end;
    vector<string> map;

    Labyrinth() {}
    Labyrinth(const vector<pair<int, int>>& start, const vector<pair<int, int>>& end, const vector<string>& map) : start(start), end(end), map(map) {}
};

class QueueItem {
  public:
    pair<int, int> cords;
    int distance;

    QueueItem() {}
    QueueItem(const pair<int, int>& cords, const int distance) : cords(cords), distance(distance) {}
};

bool isNotVisited(const set<pair<int, int>>& visited, const pair<int, int>& cords) {
  return visited.find(cords) == visited.end();
}

long long traverseLabyrinth(const vector<string>& labyrinth, const int i, const int j, const int distance, set<pair<int, int>>& visited, queue<QueueItem>& queue) {
  visited.insert({i , j});
  if (i >= 0 && i <= labyrinth.size() - 1 && j >= 0 && j <= labyrinth[i].size() - 1 && labyrinth[i][j] != '#') {
    char cur = labyrinth[i][j];
    if (cur == 'S') return distance;
    if (isNotVisited(visited, {i + 1, j})) queue.push(QueueItem({i + 1, j}, distance + 1));
    if (isNotVisited(visited, {i - 1, j})) queue.push(QueueItem({i - 1, j}, distance + 1));
    if (isNotVisited(visited, {i, j + 1})) queue.push(QueueItem({i, j + 1}, distance + 1));
    if (isNotVisited(visited, {i, j - 1})) queue.push(QueueItem({i, j - 1}, distance + 1));
  }
  QueueItem next = queue.front();
  queue.pop();
  return traverseLabyrinth(labyrinth, next.cords.first, next.cords.second, next.distance, visited, queue);
}

long long calculateSteps(const vector<string>& labyrinth, const int i, const int j) {
  set<pair<int, int>> visited;
  queue<QueueItem> queue;
  return traverseLabyrinth(labyrinth, i, j, 0, visited, queue);
}

long long calculateResult(const vector<Labyrinth>& labyrinths) {
  vector<long long> resultList;
  for (const auto& labyrinth : labyrinths) {
    long long labyrinthTotal = 0;
    for (const auto& start : labyrinth.start) {
      labyrinthTotal += calculateSteps(labyrinth.map, start.first, start.second);
    }
    resultList.push_back(labyrinthTotal);
  }
  
  long long result = 1;
  for (const long long& value : resultList) {
    result *= value;
  }
  return result;
}

void findChars(const string& lineText, const int i, const char c, vector<pair<int, int>>& list) {
  for (int j = lineText.find(c); j != string::npos; j = lineText.find(c, j + 1)) {
    list.push_back({i, j});
  }
}

int main() {
  vector<Labyrinth> labyrinths;
  string lineText;
  ifstream InputFile("input.txt");
  vector<pair<int, int>> start;
  vector<pair<int, int>> end;
  vector<string> map;
  int i = 0;
  while (getline(InputFile, lineText)) {
    if (lineText.size() == 0) {
      labyrinths.push_back(Labyrinth(start, end, map));
      map.clear();
      start.clear();
      end.clear();
      i = 0;
    } else {
      findChars(lineText, i, '@', start);
      findChars(lineText, i, 'S', end);
      map.push_back(lineText);
      i++;
    }
  }
  labyrinths.push_back(Labyrinth(start, end, map));
  cout << "Result: " << calculateResult(labyrinths);
  return 0;
}