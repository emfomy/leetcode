#include <vector>
using namespace std;

// Topology Sort
//
// Use output as queue.
class TopologySort {
  using Edge = pair<int, int>;  // from, to

 public:
  vector<int> sort(const int n, const vector<Edge>& edges) {
    auto graph = vector<vector<int>>(n);
    auto inDeg = vector<int>(n);
    for (const auto [u, v] : edges) {
      graph[u].push_back(v);
      ++inDeg[v];
    }

    // Init
    auto orders = vector<int>();
    orders.reserve(n);
    for (int u = 0; u < n; ++u) {
      if (inDeg[u] == 0) orders.push_back(u);
    }

    // BFS
    for (int i = 0; i < orders.size(); ++i) {
      // Early stop
      if (orders.size() == n) break;

      int u = orders[i];
      for (int v : graph[u]) {
        if (--inDeg[v] == 0) orders.push_back(v);
      }
    }

    // Not reachable
    if (orders.size() < n) return {};

    return orders;
  }
};
