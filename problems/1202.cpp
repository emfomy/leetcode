// Source: https://leetcode.com/problems/smallest-string-with-swaps
// Title: Smallest String With Swaps
// Difficulty: Medium
// Author: Mu Yang <http://muyang.pro>

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// You are given a string `s`, and an array of pairs of indices in the string`pairs`where`pairs[i] =[a, b]`indicates 2 indices(0-indexed) of the string.
//
// You canswap the characters at any pair of indices in the given`pairs`**any number of times**.
//
// Return thelexicographically smallest string that `s`can be changed to after using the swaps.
//
// **Example 1:**
//
// ```
// Input: s = "dcab", pairs = [[0,3],[1,2]]
// Output: "bacd"
// **Explanation:**
// Swap s[0] and s[3], s = "bcad"
// Swap s[1] and s[2], s = "bacd"
// ```
//
// **Example 2:**
//
// ```
// Input: s = "dcab", pairs = [[0,3],[1,2],[0,2]]
// Output: "abcd"
// **Explanation: **
// Swap s[0] and s[3], s = "bcad"
// Swap s[0] and s[2], s = "acbd"
// Swap s[1] and s[2], s = "abcd"```
//
// **Example 3:**
//
// ```
// Input: s = "cba", pairs = [[0,1],[1,2]]
// Output: "abc"
// **Explanation: **
// Swap s[0] and s[1], s = "bca"
// Swap s[1] and s[2], s = "bac"
// Swap s[0] and s[1], s = "abc"
// ```
//
// **Constraints:**
//
// - `1 <= s.length <= 10^5`
// - `0 <= pairs.length <= 10^5`
// - `0 <= pairs[i][0], pairs[i][1] <s.length`
// - `s`only contains lower case English letters.
//
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#include <numeric>
#include <vector>

using namespace std;

// Union-Find
//
// Use union find to group the locations by the pairs.
// Next sort each group.
class Solution {
  struct UnionFind {
    vector<int> parents;
    vector<int> ranks;

    UnionFind(int n) : parents(n), ranks(n, 0) {  //
      iota(parents.begin(), parents.end(), 0);
    }

    int find(int x) {
      if (parents[x] != x) {
        parents[x] = find(parents[x]);
      }
      return parents[x];
    }

    void unite(int x, int y) {
      x = find(x);
      y = find(y);
      if (x == y) return;

      // Ensure rank(x) >= rank(y)
      if (ranks[x] < ranks[y]) swap(x, y);

      // Merge y into x
      if (ranks[x] == ranks[y]) ++ranks[x];
      parents[y] = x;
    }
  };

 public:
  string smallestStringWithSwaps(string& s, const vector<vector<int>>& pairs) {
    const int n = s.size();

    // Union Find
    auto uf = UnionFind(n);
    for (const auto& edge : pairs) {
      uf.unite(edge[0], edge[1]);
    }

    // Grouping
    auto substr = vector<string>(n);
    for (int i = 0; i < n; ++i) {
      int p = uf.find(i);
      substr[p].push_back(s[i]);
    }

    // Sort
    for (int p = 0; p < n; ++p) {
      sort(substr[p].begin(), substr[p].end());
    }

    // Answer
    for (int i = n - 1; i >= 0; --i) {
      int p = uf.find(i);
      s[i] = substr[p].back();
      substr[p].pop_back();
    }

    return s;
  }
};
