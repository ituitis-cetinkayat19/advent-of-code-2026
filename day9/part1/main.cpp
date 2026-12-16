#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <map>
using namespace std;

enum Tile {
  OBSTACLE,
  DAMAGED,
  VERTICAL,
  HORIZONTAL,
  BOTTOM_RIGHT,
  BOTTOM_LEFT,
  TOP_RIGHT,
  TOP_LEFT
};

enum Side {
  TOP,
  BOTTOM,
  RIGHT,
  LEFT
};

enum Open {
  NO,
  DAMAGED_OPEN,
  YES
};

Open isSideOpen(const vector<vector<Tile>>& mainboard, const int i, const int j, const Side& side) {
  if (i < 0 || i > mainboard.size() -1 || j < 0 || j > mainboard[i].size() - 1) return NO;
  unordered_map<Side, unordered_set<Tile>> openSideTiles = {
    {TOP, {VERTICAL, BOTTOM_RIGHT, BOTTOM_LEFT}},
    {BOTTOM, {VERTICAL, TOP_RIGHT, TOP_LEFT}},
    {RIGHT, {HORIZONTAL, TOP_LEFT, BOTTOM_LEFT}},
    {LEFT, {HORIZONTAL, TOP_RIGHT, BOTTOM_RIGHT}}
  };
  if (mainboard[i][j] == DAMAGED) return DAMAGED_OPEN;
  unordered_set<Tile> tileSet = openSideTiles[side];
  return tileSet.find(mainboard[i][j]) != tileSet.end() ? YES : NO;
}

bool hasOpenSide(const unordered_set<Side>& useSides, const Side& side) {
  return useSides.find(side) != useSides.end();
}

Tile determinePipe(const unordered_set<Side>& useSides) {
  map<pair<Side, Side>, Tile> openSideTileMap = {
    {{TOP, BOTTOM}, VERTICAL},
    {{LEFT, RIGHT}, HORIZONTAL},
    {{BOTTOM, RIGHT}, BOTTOM_RIGHT},
    {{BOTTOM, LEFT}, BOTTOM_LEFT},
    {{TOP, RIGHT}, TOP_RIGHT},
    {{TOP, LEFT}, TOP_LEFT}
  };
  for (const auto& [key, value] : openSideTileMap) {
    if (hasOpenSide(useSides, key.first) && hasOpenSide(useSides, key.second))
      return value;
  }
  return DAMAGED;
}

void determineValue(vector<vector<Tile>>& mainboard, const int i, const int j) {
  if (i < 0 || i > mainboard.size() -1 || j < 0 || j > mainboard[i].size() - 1 || mainboard[i][j] != DAMAGED) return;

  Open topOpen = isSideOpen(mainboard, i-1, j, TOP);
  Open bottomOpen = isSideOpen(mainboard, i+1, j, BOTTOM);
  Open leftOpen = isSideOpen(mainboard, i, j-1, LEFT);
  Open rightOpen = isSideOpen(mainboard, i, j+1, RIGHT);
  unordered_map<Side, Open> openMap = {{TOP, topOpen}, {BOTTOM, bottomOpen}, {LEFT, leftOpen}, {RIGHT, rightOpen}};

  unordered_set<Side> pipeOpenSides;
  unordered_set<Side> damagedOpenSides;
  unordered_set<Side> totalOpenSides;

  for (const auto& [key, value] : openMap) {
    if (value == YES || value == DAMAGED_OPEN) {
      totalOpenSides.insert(key);
      if (value == YES) {
        pipeOpenSides.insert(key);
      } else {
        damagedOpenSides.insert(key);
      }
    }
  }

  unordered_set<Side> useSides;
  vector<unordered_set<Side>> sideList = {totalOpenSides, pipeOpenSides, damagedOpenSides};
  for (const auto& sides : sideList) {
    if (sides.size() < 2) return;
    if (sides.size() == 2) {
      useSides = sides;
      break;
    }
  }

  mainboard[i][j] = determinePipe(useSides);

  determineValue(mainboard, i-1, j);
  determineValue(mainboard, i+1, j);
  determineValue(mainboard, i, j-1);
  determineValue(mainboard, i, j+1);  
}

long long calculateCost(vector<vector<Tile>>& mainboard) {
  long long result = 0;
  unordered_map<Tile, long long> tileCostMap = {
    {VERTICAL, 2},
    {HORIZONTAL, 3},
    {BOTTOM_RIGHT, 5},
    {BOTTOM_LEFT, 7},
    {TOP_RIGHT, 11},
    {TOP_LEFT, 13}
  };
  for (int i = 0; i < mainboard.size(); i++) {
    for (int j = 0; j < mainboard.size(); j++) {
      Tile tile = mainboard[i][j];
      if (tileCostMap.find(tile) == tileCostMap.end()) continue;
      result += tileCostMap[tile] * (1 + i + 1000 * j);
    }
  }
  return result;
}

long long calculateResult(vector<vector<Tile>>& mainboard) {
  for(int i = 0; i < mainboard.size(); i++) {
    for (int j = 0; j < mainboard[i].size(); j++) {
      determineValue(mainboard, i, j);
    }
  }
  return calculateCost(mainboard);
}

int main() {
  string lineText;
  vector<vector<Tile>> mainboard;
  ifstream InputFile("input.txt");
  unordered_map<char, Tile> tileMap = {{'#', OBSTACLE}, {'.', DAMAGED}, {'|', VERTICAL}, {'-', HORIZONTAL}, {'F', BOTTOM_RIGHT}, {'7', BOTTOM_LEFT}, {'L', TOP_RIGHT}, {'J', TOP_LEFT}};
  while (getline(InputFile, lineText)) {
    vector<Tile> tileList;
    for (const char& c : lineText) {
      tileList.push_back(tileMap[c]);
    }
    mainboard.push_back(tileList);
  }
  cout << "Result: " << calculateResult(mainboard);
  return 0;
}