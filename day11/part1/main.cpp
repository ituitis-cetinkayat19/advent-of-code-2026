#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <vector>
using namespace std;

enum Comparison {
  LT,
  GT
};

enum Operation {
  ADD,
  SUBTRACT
};

class Condition {
  public:
    bool noCond = false;
    Comparison comp;
    long long value;

    Condition() : noCond(true) {}
    Condition(const Comparison& comp, const long long& value) : comp(comp), value(value) {}

    bool passes(const long long& acc) const {
      if (noCond) return true;
      return comp == LT ? acc < value : acc > value;
    }
};

class Instruction {
  public:
    Condition condition;
    pair<string, string> args;
    Operation operation;

    Instruction(const Condition& condition, const pair<string, string>& args, const Operation& operation) : condition(condition), args(args), operation(operation) {}
    Instruction(const pair<string, string>& args, const Operation& operation) : args(args), operation(operation) {}

    long long applyInstruction(const long long& acc) const {
      if (condition.passes(acc)) {
        long long first = args.first == "acc" ? acc : stoll(args.first);
        long long second = args.second == "acc" ? acc : stoll(args.second);
        return operation == ADD ? first + second : first - second;
      }
      return acc;
    }
};

long long calculateResult(const vector<Instruction>& instructions) {
  long long acc = 2026;
  for (const Instruction& i : instructions) {
    acc = i.applyInstruction(acc);
  }
  return acc;
}

void readWords(stringstream& ss, const int count, string& word) {
  for (int i = 0; i < count; i++) {
    ss >> word;
  }
}

int main() {
  vector<Instruction> instructions;
  string lineText;
  ifstream InputFile("input.txt");
  while (getline(InputFile, lineText)) {
    stringstream ss(lineText);
    string first, op, second, comp, value;
    readWords(ss, 3, first);
    readWords(ss, 1, op);
    Operation operation = op == "+" ? ADD : SUBTRACT;
    readWords(ss, 1, second);

    if (!(ss >> comp)) {
      instructions.push_back(Instruction({first, second}, operation));
      continue;
    }
    readWords(ss, 2, comp);
    Comparison comparison = comp == "<" ? LT : GT;
    readWords(ss, 1, value);
    instructions.push_back(Instruction(Condition(comparison, stoll(value)), {first, second}, operation));
  }
  cout << "Result: " << calculateResult(instructions);
  return 0;
}