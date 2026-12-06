#include <iostream>
#include <fstream>
#include <string>
#include <map>
using namespace std;

enum WayPoint {
  RED,
  ORANGE,
  YELLOW,
  GREEN,
  BLUE,
  VIOLET
};

int calculateResult(const string& program) {
  WayPoint currentPoint = RED;
  int result = 0;
  map<char, WayPoint> wayPointMap = { {'r', RED}, {'o', ORANGE}, {'y', YELLOW}, {'g', GREEN}, {'b', BLUE}, {'v', VIOLET} };

  for (const char c : program) {
    WayPoint newPoint = wayPointMap[c];
    if (newPoint == currentPoint) {
      result += 6;
    } else if (newPoint > currentPoint) {
      result += newPoint - currentPoint;
    } else {
      result += 6 - (currentPoint - newPoint);
    }
    currentPoint = newPoint;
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