// Source: https://leetcode.com/problems/maximum-number-of-items-from-sale-ii
// Title: Maximum Number of Items From Sale II
// Difficulty: Medium
// Author: Mu Yang <http://muyang.pro>

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// You are given a 2D integer array `items`, where `items[i] = [factor_i, price_i]` represents the `i^th` item. You are also given an integer `budget`.
//
// There are unlimited copies of each item available for purchase. You may buy any number of copies of any items such that the total cost of the purchased copies is at most `budget`.
//
// After buying items, you may receive free copies according to the following rules:
//
// - Each purchased copy of item `i` can give you **at most one** free copy of another item `j`.
// - The free item must satisfy `i != j` and `factor_i` divides `factor_j`.
// - For each ordered pair `(i, j)`, you can receive a free copy of item `j` from purchases of item `i` **at most once**, regardless of how many copies of item `i` you buy.
// - The same item `j` can be received multiple times for free if it is received from purchases of different item types.
//
// Return the **maximum total number of item copies** you can obtain, including both purchased copies and free copies, while spending at most `budget` on purchased items.
//
// **Example 1:**
//
// ```
// Input: items = [[1,6],[2,4],[3,5]], budget = 19
// Output: 5
// Explanation:
// - You can buy 2 copies of item 0 and 1 copy of item 1 for a total cost of `2 * 6 + 4 = 16`, which is not greater than `budget = 19`.
// - One purchased copy of item 0 gives 1 free copy of item 1, because `factor_0 = 1` divides `factor_1 = 2`.
// - The other purchased copy of item 0 gives 1 free copy of item 2, because `factor_0 = 1` divides `factor_2 = 3`.
// - You leave with 3 purchased copies and 2 free copies, for a total of 5 item copies.
// ```
//
// **Example 2:**
//
// ```
// Input: items = [[2,8],[1,10],[6,6],[4,12],[5,20],[5,17]], budget = 35
// Output: 7
// Explanation:
// - You can buy 2 copies of item 0, 1 copy of item 1, and 1 copy of item 2 for a total cost of `2 * 8 + 10 + 6 = 32`, which is not greater than `budget = 35`.
// - One purchased copy of item 0 gives 1 free copy of item 2, because `factor_0 = 2` divides `factor_2 = 6`.
// - The other purchased copy of item 0 gives 1 free copy of item 3, because `factor_0 = 2` divides `factor_3 = 4`.
// - The purchased copy of item 1 gives 1 free copy of item 2, because `factor_1 = 1` divides `factor_2 = 6`.
// - Buying item 2 gives no free copy, because `factor_2 = 6` does not divide the factor of any other item.
// - You leave with 4 purchased copies and 3 free copies, for a total of 7 item copies.
// ```
//
// **Constraints:**
//
// - `1 <= items.length <= 10^5`
// - `items[i] = [factor_i, price_i]`
// - `1 <= factor_i <= items.length`
// - `1 <= price_i <= 10^9`
// - `1 <= budget <= 10^9`
//
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#include <algorithm>
#include <climits>
#include <vector>

using namespace std;

// Greedy + Sort
//
// We can precompute the max number of free copies we can get by factor.
// We first count the factors (since factor <= n, we use an array to store the counts).
// For each factor f, sum the count of f, 2f, 3f, ... to get the number of free copies.
//
// For item i, say it can get at most t copies, then we treat as there are t different item#i.
// Now we convert the problem into a bounded knapsack problem.
// Note that now we assume that we only take the items that can give you free copies.
//
// Since all items have the same value (value = 2, one paid + one free),
// we can use greedy instead.
//
// Sort the items by the prices.
// We greedily pick the cheapest items.
// If there are still budget remaining, then we take the next cheapest items.
// Keep the process until the price is at least twice the cheapest price.
// Finally, we pick the cheapest items (without free copies).
class Solution {
  using Item2 = pair<int, int>;  // price, count

 public:
  int maximumSaleItems(const vector<vector<int>>& items, int budget) {
    const int n = items.size();

    // Prepare, O(nlogn)
    auto freqs = vector<int>(n + 1);   // freq by factor
    auto counts = vector<int>(n + 1);  // free copy for each factor
    for (int i = 0; i < n; ++i) {
      const int factor = items[i][0];
      ++freqs[factor];
    }
    for (int factor = 1; factor <= n; ++factor) {
      if (freqs[factor] == 0) continue;  // skip

      int copy = -1;  // exclude self (i == j)
      for (int f = factor; f <= n; f += factor) {
        copy += freqs[f];
      }
      counts[factor] = copy;
    }

    // Prepare, O(n)
    int minPrice = INT_MAX;
    auto item2s = vector<Item2>(n);
    for (int i = 0; i < n; ++i) {
      const int factor = items[i][0];
      const int price = items[i][1];
      item2s[i] = {price, counts[factor]};
      minPrice = min(minPrice, price);
    }

    // Sort
    sort(item2s.begin(), item2s.end());

    // Greedy
    int sales = 0;
    for (const auto [price, count] : item2s) {
      // if (price >= 2 * minPrice) break;  // 2 * minPrice might overflow
      if (price - minPrice >= minPrice) break;  // too expensive

      int take = min(count, budget / price);
      sales += 2 * take;
      budget -= take * price;
    }
    sales += budget / minPrice;

    return sales;
  }
};
