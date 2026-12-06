#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <vector>
using namespace std;

enum WayPoint {
  RED,
  ORANGE,
  YELLOW,
  GREEN,
  BLUE,
  VIOLET
};

void addValue(map<WayPoint, int>& wayPointCounts, const WayPoint& wayPoint) {
  if (wayPointCounts.find(wayPoint) != wayPointCounts.end()) {
    wayPointCounts[wayPoint]++;
  } else {
    wayPointCounts[wayPoint] = 1;
  }
}

int calculateWaypointSwitch(const WayPoint& currentWayPoint, const WayPoint& wayPoint) {
  return wayPoint > currentWayPoint ? wayPoint - currentWayPoint : (6 - (currentWayPoint - wayPoint));
}

int calculateResult(const string& program) {
  WayPoint currentWayPoint = RED;
  int result = 0;
  map<char, WayPoint> wayPointMap = { {'r', RED}, {'o', ORANGE}, {'y', YELLOW}, {'g', GREEN}, {'b', BLUE}, {'v', VIOLET} };
  map<WayPoint, int> wayPointCounts;
  for (const char c : program) {
    addValue(wayPointCounts, wayPointMap[c]);
  }
  vector<WayPoint> readOrder = {RED, VIOLET, BLUE, GREEN, YELLOW, ORANGE};
  for (const WayPoint& wayPoint : readOrder) {
    int count = wayPointCounts[wayPoint];
    if (count == 0) continue;
    if (wayPoint == currentWayPoint) {
      result += 6 * count;
    } else {
      result += 6 * (count - 1) + calculateWaypointSwitch(currentWayPoint, wayPoint);
    }
    currentWayPoint = wayPoint;
  }
  return result;
}

int main() {
  string program;
  ifstream InputFile("input.txt");
  getline(InputFile, program);
  cout << "Result: " << calculateResult(program);
  return 0;
}