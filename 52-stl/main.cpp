// https://github.com/leafyoung/FN6805/tree/main/52-stl

#include <iostream>

#include "tests.h"

using namespace std;

int main() {
  cout << boolalpha;

  test_vector();

  test_iota();
  test_for_each();

  test_binary_search();
  // throw logic_error("stop here");

  test_set1();
  test_set2();
  test_set3();
  test_map();

  test_find();

  test_search();
  test_return();

  test_reverse();
  test_count();

  test_for_each_parallel();

  test_copy_if();

  test_search_all();
  test_sum_of_products();
  test_doubled();
}