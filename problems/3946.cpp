// Source: https://leetcode.com/problems/maximum-number-of-items-from-sale-i
// Title: Maximum Number of Items From Sale I
// Difficulty: Medium
// Author: Mu Yang <http://muyang.pro>

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// You are given a 2D integer array `items`, where `items[i] = [factor_i, price_i]` represents the `i^th` item. You are also given an integer `budget`.
//
// There are unlimited copies of each item available for purchase. You may buy any number of copies of any items such that the total cost of the purchased copies is at most `budget`.
//
// After buying items, you may receive free copies according to the following rules:
//
// - For each item `i` that you bought **at least one copy** of, you receive **one free copy** of every item `j` such that `j != i` and `factor_i` divides `factor_j`.
// - Buying multiple copies of the same item `i` does **not** give additional free copies through item `i`.
// - The same item `j` can be received multiple times for free if it is received from purchases of different item types.
//
// Return the **maximum total number of item copies** you can obtain, including both purchased copies and free copies, while spending at most `budget` on purchased items.
//
// **Example 1:**
//
// ```
// Input: items = [[6,2],[2,6],[3,4]], budget = 9
// Output: 4
// Explanation:
// - You can buy 2 copies of item 0 and 1 copy of item 2 for a total cost of `2 * 2 + 4 = 8`, which is not greater than `budget = 9`.
// - Buying item 2 gives 1 free copy of item 0, because `factor_2 = 3` divides `factor_0 = 6`.
// - You leave with 3 purchased copies and 1 free copy, for a total of 4 item copies.
// ```
//
// **Example 2:**
//
// ```
// Input: items = [[2,4],[3,2],[4,1],[6,4],[12,4]], budget = 8
// Output: 10
// Explanation:
// - You can buy 1 copy of item 0, 1 copy of item 1, and 2 copies of item 2 for a total cost of `4 + 2 + 2 * 1 = 8`.
// - Buying item 0 gives 1 free copy of items 2, 3, and 4.
// - Buying item 1 gives 1 free copy of items 3 and 4.
// - Buying item 2 gives 1 free copy of item 4.
// - Thus, you receive 6 free copies. You leave with 4 purchased copies and 6 free copies, for a total of 10 item copies.
// ```
//
// **Constraints:**
//
// - `1 <= items.length <= 1000`
// - `items[i] = [factor_i, price_i]`
// - `1 <= factor_i, price_i <= 1500`
// - `1 <= budget <= 1500`
//
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#include <algorithm>
#include <climits>
#include <vector>

using namespace std;

// DP
//
// We first precompute the additional free copies for each item.
// We can treat it as if the first item of each type carries a bonus value
// (the gain from increasing the number of free copies).
//
// Say X is the cheapest type, and Y is the subsequent items of another type.
// Since value(X) >= 1 = value(Y), and price(X) <= price(Y),
// we will never pick the subsequent items (except the cheapest type).
//
// Now we assume that the each type has only one item,
// then the problem becomes 0/1 knapsack problem.
// We can use DP to solve it.
// Let DP[j] be the maximum value with spending j.
// We loop for all item.
// For each item i, we loop through all possible spending j and update DP[j].
//
// Now base on the result of the knapsack problem.
// Say the cheapest item is C.
// For each possible spending j, we use the remaining budget (budget - j)
// to buy as much C as we can, and take the maximum over all j.
//
// This is correct since:
// - Every choice is valid. If C is not picked in the knapsack,
//   then the first C we buy is worth value(C) >= 1, but we only count 1.
// - The best choice is covered. Say the best choice spends j on the first items,
//   then DP[j] is at least its value, and the rest are all C.
class Solution {
  using Itme2 = pair<int, int>;  // price, value

 public:
  int maximumSaleItems(const vector<vector<int>>& items, int budget) {
    const int n = items.size();

    // Prepare, O(n^2)
    int minPrice = INT_MAX;
    auto scores = vector<Itme2>(n);
    for (int i = 0; i < n; ++i) {
      // factor_i divides factor_j, when i = j, which covers the initial value 1
      const int factor = items[i][0];
      const int price = items[i][1];
      int value = 0;
      for (int j = 0; j < n; ++j) {
        value += (items[j][0] % factor == 0);
      }
      scores[i] = {price, value};
      minPrice = min(minPrice, price);
    }

    // Knapsack problem, O(n * budget)
    auto dp = vector<int>(budget + 1);
    for (const auto [price, value] : scores) {
      for (int j = budget; j >= price; --j) {  // loop from largest for 0/1 knapsack
        dp[j] = max(dp[j], dp[j - price] + value);
      }
    }

    // Find max sale
    int maxSale = 0;
    for (int j = 0; j <= budget; ++j) {
      maxSale = max(maxSale, dp[j] + (budget - j) / minPrice);
    }

    return maxSale;
  }
};
