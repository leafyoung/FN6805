#include <iostream>
#include <vector>
#include <iomanip>

// Does n reach 1?
bool three_n_plus_1_problem(unsigned int n) {
  if (n == 0) { // 0 stays 0 forever: never reaches 1
    return false;
  }

  if (n == 1) {
    return true;
  }
  if (n % 2 == 0) {
    n /= 2;
  } else {
    n = 3 * n + 1;
  }
  return three_n_plus_1_problem(n);
}

// Show me what's the sequence
bool three_n_plus_1_problem(unsigned int n, vector<int> &seq) {
    return true;
}

// The sequence result is complex, so we need to write a function to do so
void test_seq(int n) {
  vector<int> seq;
  cout << three_n_plus_1_problem(n, seq) << '\n';
  cout << seq.size() << ": ";
  for (auto v : seq) {
    cout << v << ", ";
  }
  cout << '\n';
  seq.clear();
}

int main() {
  cout << std::boolalpha;

  test_seq(10);
  test_seq(100);
}