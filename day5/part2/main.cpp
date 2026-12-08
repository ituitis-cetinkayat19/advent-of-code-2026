#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
#include <algorithm>
#include <memory>
#include <numeric>
#include <unordered_set>
using namespace std;

class Operation {
  public:
    virtual int apply(int value) = 0;
    virtual ~Operation() = default;
};

class Append : public Operation {
  public:
    int param;

    Append(const int param) : param(param) {}

    int apply(int value) override {
      if (value == 0) return param;
      return stoi(to_string(value) + to_string(param));
    }
};

class Multiply : public Operation {
  public:
    int param;

    Multiply(const int param) : param(param) {}

    int apply(int value) override {
      return value * param;
    }
};

class Divide : public Operation {
  public:
    int param;

    Divide(const int param) : param(param) {}

    int apply(int value) override {
      return value / param;
    }
};

class Replace : public Operation {
  public:
    int firstParam;
    int secondParam;
    
    Replace(const int firstParam, const int secondParam) : firstParam(firstParam), secondParam(secondParam) {}

    int apply(int value) override {
      size_t pos = 0;
      string valueString = to_string(value);
      string firstParamString = to_string(firstParam);
      string secondParamString = to_string(secondParam);

      while ((pos = valueString.find(firstParamString, pos)) != string::npos) {
        valueString.replace(pos, firstParamString.length(), secondParamString);
        pos += secondParamString.length();
      }
      return stoi(valueString);
    }
};

class Octal : public Operation {
  public:
    int apply(int value) override {
      if (value == 0) return 0;
      string result = "";
      while (value > 0) {
        result += to_string(value % 8);
        value = value / 8;
      }
      reverse(result.begin(), result.end());
      return stoi(result);
    }
};

class Backspace : public Operation {
  public:
    int apply(int value) override {
      return value / 10;
    }
};

unique_ptr<Operation> getOpFromText(const string& opText) {
  if (opText == "bksp") return make_unique<Backspace>();
  if (opText == "oct") return make_unique<Octal>();
  if (opText.find("->") != string::npos) {
    int arrowIndex = opText.find("->");
    int firstValue = stoi(opText.substr(0, arrowIndex));
    int secondValue = stoi(opText.substr(arrowIndex + 2, opText.size() - (arrowIndex + 2)));
    return make_unique<Replace>(firstValue, secondValue);
  }
  if (opText.find("/") == 0) return make_unique<Divide>(stoi(opText.substr(1)));
  if (opText.find("*") == 0) return make_unique<Multiply>(stoi(opText.substr(1)));
  return make_unique<Append>(stoi(opText));
}

int applyOp(const unique_ptr<Operation>& op, int number) {
  int newNumber = op->apply(number);
  if (newNumber < 10000) {
    number = newNumber;
  }
  return number;
}

vector<int> permutateOps(const vector<unique_ptr<Operation>>& ops) {
  vector<int> result = {0};
  unordered_set<int> resultSet = {0};
  for (int i = 0 ; i < result.size(); i++) {
    for (const auto& op : ops) {
      int value = applyOp(op, result[i]);
      if (resultSet.insert(value).second) {
        result.push_back(value);
      }
    }
  }
  return result;
}

int calculateResult(const vector<unique_ptr<Operation>>& ops) {
  vector<int> result = permutateOps(ops);
  return accumulate(result.begin(), result.end(), 0);
}

int main() {
  vector<unique_ptr<Operation>> ops;
  string lineText;
  ifstream InputFile("input.txt");

  getline(InputFile, lineText);
  string opText;
  stringstream ss(lineText);
  while (ss >> opText) {
    ops.push_back(getOpFromText(opText.substr(1, opText.size() - 2)));
  }
  cout << "Result: " << calculateResult(ops);
  return 0;
}