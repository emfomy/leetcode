// Source: https://leetcode.com/problems/find-subtree-sizes-after-changes
// Title: Find Subtree Sizes After Changes
// Difficulty: Medium
// Author: Mu Yang <http://muyang.pro>

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// You are given a tree rooted at node 0 that consists of `n` nodes numbered from `0` to `n - 1`. The tree is represented by an array `parent` of size `n`, where `parent[i]` is the parent of node `i`. Since node 0 is the root, `parent[0] == -1`.
//
// You are also given a string `s` of length `n`, where `s[i]` is the character assigned to node `i`.
//
// We make the following changes on the tree **one** time **simultaneously** for all nodes `x` from `1` to `n - 1`:
//
// - Find the **closest** node `y` to node `x` such that `y` is an ancestor of `x`, and `s[x] == s[y]`.
// - If node `y` does not exist, do nothing.
// - Otherwise, **remove** the edge between `x` and its current parent and make node `y` the new parent of `x` by adding an edge between them.
//
// Return an array `answer` of size `n` where `answer[i]` is the **size** of the <button>subtree</button> rooted at node `i` in the **final** tree.
//
// **Example 1:**
//
// ```
// Input: parent = [-1,0,0,1,1,1], s = "abaabc"
// Output: [6,3,1,1,1,1]
// Explanation:
// https://assets.leetcode.com/uploads/2024/08/15/graphex1drawio.png
// The parent of node 3 will change from node 1 to node 0.
// ```
//
// **Example 2:**
//
// ```
// Input: parent = [-1,0,4,0,1], s = "abbba"
// Output: [5,2,1,1,1]
// Explanation:
// https://assets.leetcode.com/uploads/2024/08/20/exgraph2drawio.png
// The following changes will happen at the same time:
// - The parent of node 4 will change from node 1 to node 0.
// - The parent of node 2 will change from node 4 to node 1.
// ```
//
// **Constraints:**
//
// - `n == parent.length == s.length`
// - `1 <= n <= 10^5`
// - `0 <= parent[i] <= n - 1` for all `i >= 1`.
// - `parent[0] == -1`
// - `parent` represents a valid tree.
// - `s` consists only of lowercase English letters.
//
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#include <stack>
#include <vector>

using namespace std;

// Traverse the tree.
// Use an array of stack for each letter to track the nodes.
// For each node, reassign it to the top of its stack.
class Solution {
 public:
  vector<int> findSubtreeSizes(vector<int>& parent, const string& s) {
    const int n = parent.size();

    // Build tree
    auto tree = vector<vector<int>>(n);
    for (int i = 1; i < n; ++i) {
      tree[parent[i]].push_back(i);
    }

    // Change
    auto ancestors = vector<stack<int>>(128);
    change(0, s, tree, ancestors, parent);

    // Rebuild tree
    tree.clear();
    tree.resize(n);
    for (int i = 1; i < n; ++i) {
      tree[parent[i]].push_back(i);
    }

    // Subtree
    auto& ans = parent;
    subtree(0, tree, ans);

    return ans;
  }

  void change(int curr, const string& s, const vector<vector<int>>& tree, vector<stack<int>>& ancestors, vector<int>& parent) {
    // Find ancestor
    if (!ancestors[s[curr]].empty()) {
      parent[curr] = ancestors[s[curr]].top();
    }

    // Add to stack
    ancestors[s[curr]].push(curr);

    // Traverse
    for (int child : tree[curr]) {
      change(child, s, tree, ancestors, parent);
    }

    // Remove from stack
    ancestors[s[curr]].pop();
  }

  int subtree(int curr, const vector<vector<int>>& tree, vector<int>& ans) {
    int size = 1;

    for (int child : tree[curr]) {
      size += subtree(child, tree, ans);
    }

    ans[curr] = size;

    return size;
  }
};

// Traverse the tree.
// Use an array of stack for each letter to track the nodes.
// If a node is not changed, add the size to its parent.
// Otherwise add the size to its new parent.
class Solution2 {
 public:
  vector<int> findSubtreeSizes(const vector<int>& parent, const string& s) {
    const int n = parent.size();

    // Build tree
    auto tree = vector<vector<int>>(n);
    for (int i = 1; i < n; ++i) {
      tree[parent[i]].push_back(i);
    }

    // Traverse
    auto ancestors = vector<stack<int>>(128);
    auto sizes = vector<int>(n, 1);
    traverse(0, s, tree, ancestors, sizes);

    return sizes;
  }

  int traverse(int curr, const string& s, const vector<vector<int>>& tree, vector<stack<int>>& ancestors, vector<int>& sizes) {
    // Find ancestor
    int ancestor = ancestors[s[curr]].empty() ? -1 : ancestors[s[curr]].top();

    // Add to stack
    ancestors[s[curr]].push(curr);

    // Traverse
    for (int child : tree[curr]) {
      sizes[curr] += traverse(child, s, tree, ancestors, sizes);
    }

    // Remove from stack
    ancestors[s[curr]].pop();

    // Update size
    if (ancestor >= 0) {
      sizes[ancestor] += sizes[curr];
      return 0;
    }

    return sizes[curr];
  }
};
