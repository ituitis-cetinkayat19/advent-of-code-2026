#include <iostream>
#include <fstream>
#include <string>
#include <vector>
using namespace std;

int calculateBarcodeCost(const string& barcode) {
  for (int cost = 1; cost < barcode.size(); cost++) {
    string instruction(cost, '?');
    bool success = true;
    for (int i = 0; i < barcode.size(); i++) {
      char barcodeChar = barcode[i];
      if (barcodeChar == '?') continue;
      int instructionIndex = i % instruction.size();
      char instructionChar = instruction[instructionIndex];
      if (instructionChar == '?') {
        instruction[instructionIndex] = barcodeChar;
      } else if (barcodeChar == instructionChar) {
        continue;
      } else {
        success = false;
        break;
      }
    }
    if (success) return cost;
  }
  return barcode.size();
}

int calculateResult(const vector<string>& barcodes) {
  int result = 0;
  for (const string& barcode : barcodes) {
    result += calculateBarcodeCost(barcode);
  }
  return result;
}

int main() {
  vector<string> barcodes;
  string lineText;
  ifstream InputFile("input.txt");
  while (getline(InputFile, lineText)) {
    barcodes.push_back(lineText);
  }
  cout << "Result: " << calculateResult(barcodes);
  return 0;
}