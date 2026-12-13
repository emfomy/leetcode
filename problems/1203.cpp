// Source: https://leetcode.com/problems/sort-items-by-groups-respecting-dependencies
// Title: Sort Items by Groups Respecting Dependencies
// Difficulty: Hard
// Author: Mu Yang <http://muyang.pro>

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// There are `n` items each belonging to zero or one of `m` groups where `group[i]` is the group that the `i`-th item belongs to and it's equal to `-1`if the `i`-th item belongs to no group. The items and the groups are zero indexed. A group can have no item belonging to it.
//
// Return a sorted list of the items such that:
//
// - The items that belong to the same group are next to each other in the sorted list.
// - There are some relations between these items where`beforeItems[i]`is a list containing all the items that should come before the`i`-th item in the sorted array (to the left of the`i`-th item).
//
// Return any solution if there is more than one solution and return an **empty list**if there is no solution.
//
// **Example 1:**
//
// **https://assets.leetcode.com/uploads/2019/09/11/1359_ex1.png**
//
// ```
// Input: n = 8, m = 2, group = [-1,-1,1,0,0,1,0,-1], beforeItems = [[],[6],[5],[6],[3,6],[],[],[]]
// Output: [6,3,4,1,5,2,0,7]
// ```
//
// **Example 2:**
//
// ```
// Input: n = 8, m = 2, group = [-1,-1,1,0,0,1,0,-1], beforeItems = [[],[6],[5],[6],[3],[],[4],[]]
// Output: []
// Explanation:This is the same as example 1 except that 4 needs to be before 6 in the sorted list.
// ```
//
// **Constraints:**
//
// - `1 <= m <= n <= 3 * 10^4`
// - `group.length == beforeItems.length == n`
// - `-1 <= group[i] <= m - 1`
// - `0 <= beforeItems[i].length <= n - 1`
// - `0 <= beforeItems[i][j] <= n - 1`
// - `i != beforeItems[i][j]`
// - `beforeItems[i]`does not contain duplicates elements.
//
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#include <unordered_set>
#include <vector>

using namespace std;

// Topology Sort
//
// For item i with group[i] = -1, treat it as a independent group with ID = i+m.
//
// Create a beforeGroups array for the groups.
// Next apply topology sort on the groups, and also apply on each group.
//
// Instead of applying topology sort on each group,
// we remove the edges between group and do it all together.
class Solution {
 public:
  vector<int> sortItems(int n, int m, vector<int>& group, const vector<vector<int>>& beforeItems) {
    const int mn = m + n;

    // Prepare
    for (int i = 0; i < n; ++i) {
      if (group[i] == -1) group[i] = i + m;
    }

    // Before groups
    auto beforeGroups = vector(mn, unordered_set<int>());
    auto beforeItems2 = vector(n, vector<int>());  // keep only those in the same group
    for (int i = 0; i < n; ++i) {
      int gi = group[i];
      for (int j : beforeItems[i]) {
        int gj = group[j];
        if (gj == gi) {
          beforeItems2[i].push_back(j);
        } else {
          beforeGroups[gi].insert(gj);
        }
      }
    }

    // Topology sort for group
    auto groupOrders = topologySort(beforeGroups);  // rank -> label
    if (groupOrders.empty()) return {};

    // Topology sort for item
    auto itemOrders = topologySort(beforeItems2);  // rank -> label
    if (itemOrders.empty()) return {};

    // Answer
    auto groupAns = vector<vector<int>>(mn);
    for (int ir = 0; ir < n; ++ir) {  // item rank
      int i = itemOrders[ir];
      int g = group[i];
      groupAns[g].push_back(i);
    }

    auto ans = vector<int>();
    ans.reserve(n);
    for (int gr = 0; gr < mn; ++gr) {  // group rank
      int g = groupOrders[gr];
      ans.insert(ans.cend(), groupAns[g].cbegin(), groupAns[g].cend());
    }

    return ans;
  }

  template <typename T>
  vector<int> topologySort(const vector<T>& befores) {
    const int n = befores.size();

    // Build graph
    auto graph = vector<vector<int>>(n);
    auto inDeg = vector<int>(n);
    for (int u = 0; u < n; ++u) {
      for (int v : befores[u]) {
        graph[v].push_back(u);
        ++inDeg[u];
      }
    }

    // Init
    auto order = vector<int>();
    order.reserve(n);
    for (int u = 0; u < n; ++u) {
      if (inDeg[u] == 0) order.push_back(u);
    }

    // BFS
    for (int i = 0; i < order.size(); ++i) {
      // Early stop
      if (order.size() == n) break;

      int u = order[i];
      for (int v : graph[u]) {
        if (--inDeg[v] == 0) order.push_back(v);
      }
    }

    // Not reachable
    if (order.size() < n) return {};

    return order;
  }
};
