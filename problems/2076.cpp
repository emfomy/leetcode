// Source: https://leetcode.com/problems/process-restricted-friend-requests
// Title: Process Restricted Friend Requests
// Difficulty: Hard
// Author: Mu Yang <http://muyang.pro>

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// You are given an integer `n` indicating the number of people in a network. Each person is labeled from `0` to `n - 1`.
//
// You are also given a **0-indexed** 2D integer array `restrictions`, where `restrictions[i] = [x_i, y_i]` means that person `x_i` and person `y_i` **cannot **become **friends**,** **either **directly** or **indirectly** through other people.
//
// Initially, no one is friends with each other. You are given a list of friend requests as a **0-indexed** 2D integer array `requests`, where `requests[j] = [u_j, v_j]` is a friend request between person `u_j` and person `v_j`.
//
// A friend request is **successful **if `u_j` and `v_j` can be **friends**. Each friend request is processed in the given order (i.e., `requests[j]` occurs before `requests[j + 1]`), and upon a successful request, `u_j` and `v_j` **become direct friends** for all future friend requests.
//
// Return a **boolean array** `result`, where each `result[j]` is `true` if the `j^th` friend request is **successful** or `false` if it is not.
//
// **Note:** If `u_j` and `v_j` are already direct friends, the request is still **successful**.
//
// **Example 1:**
//
// ```
// Input: n = 3, restrictions = [[0,1]], requests = [[0,2],[2,1]]
// Output: [true,false]
// **Explanation:
// **Request 0: Person 0 and person 2 can be friends, so they become direct friends.
// Request 1: Person 2 and person 1 cannot be friends since person 0 and person 1 would be indirect friends (1--2--0).
// ```
//
// **Example 2:**
//
// ```
// Input: n = 3, restrictions = [[0,1]], requests = [[1,2],[0,2]]
// Output: [true,false]
// **Explanation:
// **Request 0: Person 1 and person 2 can be friends, so they become direct friends.
// Request 1: Person 0 and person 2 cannot be friends since person 0 and person 1 would be indirect friends (0--2--1).
// ```
//
// **Example 3:**
//
// ```
// Input: n = 5, restrictions = [[0,1],[1,2],[2,3]], requests = [[0,4],[1,2],[3,1],[3,4]]
// Output: [true,false,true,false]
// **Explanation:
// **Request 0: Person 0 and person 4 can be friends, so they become direct friends.
// Request 1: Person 1 and person 2 cannot be friends since they are directly restricted.
// Request 2: Person 3 and person 1 can be friends, so they become direct friends.
// Request 3: Person 3 and person 4 cannot be friends since person 0 and person 1 would be indirect friends (0--4--3--1).
// ```
//
// **Constraints:**
//
// - `2 <= n <= 1000`
// - `0 <= restrictions.length <= 1000`
// - `restrictions[i].length == 2`
// - `0 <= x_i, y_i <= n - 1`
// - `x_i != y_i`
// - `1 <= requests.length <= 1000`
// - `requests[j].length == 2`
// - `0 <= u_j, v_j <= n - 1`
// - `u_j != v_j`
//
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#include <numeric>
#include <utility>
#include <vector>

using namespace std;

// Union-Find
//
// Use union find for the friendship.
//
// For each request (u, v), we check if it violates the any restriction (x, y).
// (u, v) violate (x, y) if u is friend of x and v is friend of y (or vice versa).
// We use union-find to compare the parents.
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

      // Ensure rank(x) >= rank(y)
      if (ranks[x] < ranks[y]) swap(x, y);

      // Merge y into x
      if (ranks[x] == ranks[y]) ++ranks[x];
      parents[y] = x;
    }
  };

 public:
  vector<bool> friendRequests(int n, const vector<vector<int>>& restrictions, const vector<vector<int>>& requests) {
    auto uf = UnionFind(n);

    auto ans = vector<bool>();
    ans.reserve(requests.size());
    for (const auto& request : requests) {
      const int x = request[0], y = request[1];
      const int px = uf.find(x), py = uf.find(y);
      bool ok = true;
      if (px != py) {  // check only if x and y are not friend
        for (const auto& restriction : restrictions) {
          const int pu = uf.find(restriction[0]), pv = uf.find(restriction[1]);
          if ((px == pu && py == pv) || (px == pv && py == pu)) {
            ok = false;
            break;
          }
        }
      }
      if (ok) uf.unite(x, y);
      ans.push_back(ok);
    }

    return ans;
  }
};
