// https://github.com/leafyoung/FN6805/tree/main/20-simple_calc

#include <iostream>
#include <string>
#include <vector>
using namespace std;

int main() {
  double x{}, y{};
  char op{};

  string dummy;

  cout << "value x> ";
  cin >> x;
  if (cin.fail()) { // nothing numeric, e.g. "abc"
    cout << "Unknown input for x\n";
    return 1; // non-zero: the program failed
  }
  getline(cin, dummy); // the rest of the line
  if (!dummy.empty()) { // e.g. "O00000000" left by "1O00000000"
    cout << "Unknown input for x\n";
    return 1;
  }

  cout << "value y> ";
  cin >> y;
  if (cin.fail()) { // nothing numeric, e.g. "abc"
    cout << "Unknown input for y\n";
    return 1; // non-zero: the program failed
  }
  getline(cin, dummy); // the rest of the line
  if (!dummy.empty()) { // e.g. "O00000000" left by "1O00000000"
    cout << "Unknown input for y\n";
    return 1;
  }

  cout << "operator (+, -, *, /)> ";
  cin >> op;

  double result{};
  bool done{false};

  switch (op) {
  case '+':
    result = x + y;
    done = true;
    break;
  case '-':
    result = x - y;
    done = true;
    break;
  case '*':
    result = x * y;
    done = true;
    break;
  case '/':
    if (y == 0) {
      cout << "division by zero\n";
      break;
    }
    result = x / y;
    done = true;
    break;
  default:
    cout << "unknown operator\n";
  }

  if (done) {
    cout << "result> " << result << '\n' << "Done\n";
  }
}