#include <iostream>
#include <fstream>
#include <string>
#include <vector>
using namespace std;

int calculateResult(const string& barcode) {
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

int main() {
  string barcode;
  string lineText;
  ifstream InputFile("input.txt");
  while (getline(InputFile, lineText)) {
    barcode += lineText;
  }
  cout << "Result: " << calculateResult(barcode);
  return 0;
}