// https://github.com/leafyoung/FN6805/tree/main/74-topological_sort
#include <iostream>
#include <map>
#include <set>
#include <string>
#include <vector>
using Graph = std::map<std::string, std::vector<std::string>>;
void visit(const std::string& node, const Graph& needs,
           std::set<std::string>& done, std::vector<std::string>& order) {
  if (done.count(node) > 0) return;
  const auto it = needs.find(node);
  if (it != needs.end()) {
    for (const auto& input : it->second) visit(input, needs, done, order);
  }
  done.insert(node);
  order.push_back(node);
}

int main() {
  const Graph needs{{"risk", {"swap_pv", "bond_pv"}},
                    {"swap_pv", {"curve"}},
                    {"bond_pv", {"curve"}},
                    {"curve", {"quotes"}}};
  std::set<std::string> done;
  std::vector<std::string> order;
  visit("risk", needs, done, order);
  for (const auto& node : order) std::cout << node << ' ';
  std::cout << '\n';
} // prints: quotes curve swap_pv bond_pv risk
