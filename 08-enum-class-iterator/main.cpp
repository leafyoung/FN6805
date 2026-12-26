// https://github.com/leafyoung/FN6805/tree/main/08-enum-class-iterator

#include <iostream>

using namespace std;

enum class Colors { Red, Green, Blue, Colors_End }; // NOLINT(performance-enum-size) tiny teaching enum; readability over storage size

// Prefix ++: advance c and return the new value
Colors &operator++(Colors &c) {
  switch (c) {
  case Colors::Red:
    return c = Colors::Green;
  case Colors::Green:
    return c = Colors::Blue;
  case Colors::Blue: // NOLINT(bugprone-branch-clone) identical Colors_End branches are intentional overflow handling
    return c = Colors::Colors_End;
  case Colors::Colors_End:
    return c = Colors::Colors_End; // managing overflow
  }
}

Colors ABC() { return Colors::Blue; }


int main() {
  for (auto v = Colors::Red; v != Colors::Colors_End; ++v) {
    cout << static_cast<int>(v) << '\n';
  }
}