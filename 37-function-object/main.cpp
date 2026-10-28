// https://github.com/leafyoung/FN6805/tree/main/37-function-object

#include <cstdlib>
#include <functional>
#include <iostream>
#include <random>
#include <utility>
#include <vector>
using namespace std;

bool Condition(const vector<int> &v) {
  for (int i : v)
    if (i % 1000 == 0)
      return true;
  return false;
}

class Test {
  vector<int> w;

public:
  Test(vector<int> w1) { w = std::move(w1); };

  bool test(const function<bool(vector<int>)>& condition) { return condition(w); }
};

int main() {
  // create random vector

  vector<int> v;
  v.reserve(500);
  for (int i = 0; i < 500; i++)
    v.push_back(rand());

  // check directly if condition is satisfied:
  cout << "Is there an entry divisible by 1000?: " << Condition(v) << '\n';

  // check through member function of Test if condition is satisfied:
  Test T(v);
  cout << "Is there an entry divisible by 1000?: " << T.test(Condition) << '\n';
}
