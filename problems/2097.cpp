// Source: https://leetcode.com/problems/valid-arrangement-of-pairs
// Title: Valid Arrangement of Pairs
// Difficulty: Hard
// Author: Mu Yang <http://muyang.pro>

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// You are given a **0-indexed** 2D integer array `pairs` where `pairs[i] = [start_i, end_i]`. An arrangement of `pairs` is **valid** if for every index `i` where `1 <= i < pairs.length`, we have `end_i-1 == start_i`.
//
// Return **any** valid arrangement of `pairs`.
//
// **Note:** The inputs will be generated such that there exists a valid arrangement of `pairs`.
//
// **Example 1:**
//
// ```
// Input: pairs = [[5,1],[4,5],[11,9],[9,4]]
// Output: [[11,9],[9,4],[4,5],[5,1]]
// **Explanation:
// **This is a valid arrangement since end_i-1 always equals start_i.
// end_0 = 9 == 9 = start_1
// end_1 = 4 == 4 = start_2
// end_2 = 5 == 5 = start_3
// ```
//
// **Example 2:**
//
// ```
// Input: pairs = [[1,3],[3,2],[2,1]]
// Output: [[1,3],[3,2],[2,1]]
// Explanation:
// This is a valid arrangement since end_i-1 always equals start_i.
// end_0 = 3 == 3 = start_1
// end_1 = 2 == 2 = start_2
// The arrangements [[2,1],[1,3],[3,2]] and [[3,2],[2,1],[1,3]] are also valid.
// ```
//
// **Example 3:**
//
// ```
// Input: pairs = [[1,2],[1,3],[2,1]]
// Output: [[1,2],[2,1],[1,3]]
// Explanation:
// This is a valid arrangement since end_i-1 always equals start_i.
// end_0 = 2 == 2 = start_1
// end_1 = 1 == 1 = start_2
// ```
//
// **Constraints:**
//
// - `1 <= pairs.length <= 10^5`
// - `pairs[i].length == 2`
// - `0 <= start_i, end_i <= 10^9`
// - `start_i != end_i`
// - No two pairs are exactly the same.
// - There **exists** a valid arrangement of `pairs`.
//
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#include <unordered_map>
#include <vector>

using namespace std;

// Eulerian Path (Hierholzer)
//
// We treat the values as nodes in a graph, and the pairs are the edges.
// A valid arrangement is an Eulerian path of the graph.
//
// Use Hierholzer algorithm to find such path:
//
// If in=out degree for all nodes, then it is a Eulerian cycle.
// If there are only two odd nodes, then it is a Eulerian path;
//   starts at out-in=1, and ends at in-out=1. (others are out=in)
// Otherwise, no Eulerian path.
//
// From the start point, arbitrarily traverse the graph.
// While encounter dead end before the path finished,
// then there must be a missing cycle.
// Now go back the previous node with remaining out degree.
// We can use a stack to track these nodes.
class Solution {
 public:
  vector<vector<int>> validArrangement(const vector<vector<int>>& pairs) {
    const int m = pairs.size();  // edge count

    // Build graph
    auto graph = unordered_map<int, vector<int>>();  // out edges
    auto degs = unordered_map<int, int>();           // out-in
    graph.reserve(m + 1);                            // at most m+1 nodes since Eulerian path exists
    degs.reserve(m + 1);
    for (const auto& edge : pairs) {
      int start = edge[0], end = edge[1];
      graph[start].push_back(end);
      ++degs[start];
      --degs[end];
    }

    // Find start
    int start = pairs[0][0];  // random pick for cycle
    for (const auto [node, deg] : degs) {
      if (deg == 1) {
        start = node;
        break;
      }
    }

    // Hierholzer
    auto st = vector<int>();
    auto path = vector<int>();  // reversed path
    st.reserve(m + 1);
    path.reserve(m + 1);
    st.push_back(start);
    while (!st.empty()) {
      int node = st.back();
      auto& adj = graph[node];

      // no out edge
      if (adj.empty()) {
        st.pop_back();
        path.push_back(node);
        continue;
      }

      // has out edges
      st.push_back(adj.back());
      adj.pop_back();
    }

    // no need to check path length
    // assert(path.size() == m+1)

    // Build answer
    auto ans = vector<vector<int>>();
    ans.reserve(m);
    for (int i = m; i > 0; --i) {  // since `path` is reversed
      ans.push_back({path[i], path[i - 1]});
    }
    return ans;
  }
};
