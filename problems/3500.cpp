// Source: https://leetcode.com/problems/minimum-cost-to-divide-array-into-subarrays
// Title: Minimum Cost to Divide Array Into Subarrays
// Difficulty: Hard
// Author: Mu Yang <http://muyang.pro>

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// You are given two integer arrays, `nums` and `cost`, of the same size, and an integer `k`.
//
// You can divide `nums` into **subarrays**. The cost of the `i^th` subarray consisting of elements `nums[l..r]` is:
//
// - `(nums[0] + nums[1] + ... + nums[r] + k * i) * (cost[l] + cost[l + 1] + ... + cost[r])`.
//
// **Note** that `i` represents the order of the subarray: 1 for the first subarray, 2 for the second, and so on.
//
// Return the **minimum** total cost possible from any valid division.
//
// **Example 1:**
//
// ```
// Input: nums = [3,1,4], cost = [4,6,6], k = 1
// Output: 110
// Explanation:
// The minimum total cost possible can be achieved by dividing `nums` into subarrays `[3, 1]` and `[4]`.
// - The cost of the first subarray `[3,1]` is `(3 + 1 + 1 * 1) * (4 + 6) = 50`.
// - The cost of the second subarray `[4]` is `(3 + 1 + 4 + 1 * 2) * 6 = 60`.
// ```
//
// **Example 2:**
//
// ```
// Input: nums = [4,8,5,1,14,2,2,12,1], cost = [7,2,8,4,2,2,1,1,2], k = 7
// Output: 985
// Explanation:
// The minimum total cost possible can be achieved by dividing `nums` into subarrays `[4, 8, 5, 1]`, `[14, 2, 2]`, and `[12, 1]`.
// - The cost of the first subarray `[4, 8, 5, 1]` is `(4 + 8 + 5 + 1 + 7 * 1) * (7 + 2 + 8 + 4) = 525`.
// - The cost of the second subarray `[14, 2, 2]` is `(4 + 8 + 5 + 1 + 14 + 2 + 2 + 7 * 2) * (2 + 2 + 1) = 250`.
// - The cost of the third subarray `[12, 1]` is `(4 + 8 + 5 + 1 + 14 + 2 + 2 + 12 + 1 + 7 * 3) * (1 + 2) = 210`.
// ```
//
// **Constraints:**
//
// - `1 <= nums.length <= 1000`
// - `cost.length == nums.length`
// - `1 <= nums[i], cost[i] <= 1000`
// - `1 <= k <= 1000`
//
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#include <algorithm>
#include <climits>
#include <cstdint>
#include <vector>

using namespace std;

// DP (TLE)
//
// The score of i-th subarray is:
// (sum of prefix nums[:r] + ki) * (sum of cost[l:r]) (here r is not exclusive).
//
// Let DP[r, i] is the max score until r with i subarrays.
// For each r and i, loop for all possible l to find the max value.
class Solution {
  static constexpr int64_t INF = LLONG_MAX / 2;

 public:
  int64_t minimumCost(const vector<int>& nums, const vector<int>& cost, int k) {
    const int n = nums.size();

    // Prefix
    auto preNums = vector<int64_t>(n + 1);
    auto preCost = vector<int64_t>(n + 1);
    for (int i = 0; i < n; ++i) {
      preNums[i + 1] = preNums[i] + nums[i];
      preCost[i + 1] = preCost[i] + cost[i];
    }

    // DP
    auto dp = vector(n + 1, vector<int64_t>(n + 1, INF));  // r, i -> max score
    dp[0][0] = 0;
    for (int l = 0; l < n; ++l) {
      for (int i = 1; i <= l + 1; ++i) {
        if (dp[l][i - 1] >= INF) continue;
        for (int r = l + 1; r <= n; ++r) {
          int64_t score = (preNums[r] + k * i) * (preCost[r] - preCost[l]);
          dp[r][i] = min(dp[r][i], dp[l][i - 1] + score);
        }
      }
    }

    // Ans = min(dp[n][:])
    return *min_element(dp.back().cbegin(), dp.back().cend());
  }
};

// DP
//
// Lets focus on k*i.
// Say we divide nums into three subarrays: A1, A2, A3.
// The sum and costs of them are S1, S2, S3 and C1, C2, C3.
//
// The total cost of A1 is (S1+         k) * C1
// The total cost of A2 is (S1+S2    + 2k) * C2
// The total cost of A3 is (S1+S2+S3 + 3k) * C3
//
// The first term (S & C) can be compute using DP without i.
// We focus on the second term (k & C).
//
// kC1 + 2kC2 + 3kC3 = k(C1 + 2C2 + 3C3).
// = k(C1+C2+C3) + k(C2+C3) + k(C3).
// Note that there are suffix.
//
// Now we compute DP in a difference perspective.
// Say we initialized with A1.
// For the first term (S&C), we have S1*C1 as the total cost.
// For the second term (k&C), we have k(C1+C2+C3) as the total cost.
// Note that we pre-add C2 and C3 in the second term.
//
// Now say we add A2 from A1.
// For the first term (S&C), we add (S1+S2)*C2 to the total cost.
// For the second term(k*C), we add k(C2+C3) to the total cost.
//
// Define DP as follows:
// DP[r] is the total cost defined as above.
// DP[0] = 0.
//
// For each r, try all possible l.
// DP[r] = min_l DP[l] + nums[:r]*costs[l:r] + k*costs[l:]
class Solution2 {
  static constexpr int64_t INF = LLONG_MAX / 2;

 public:
  int64_t minimumCost(const vector<int>& nums, const vector<int>& cost, int k) {
    const int n = nums.size();

    // Prefix
    auto preNums = vector<int64_t>(n + 1);
    auto sufCost = vector<int64_t>(n + 1);
    for (int i = 0; i < n; ++i) {
      preNums[i + 1] = preNums[i] + nums[i];
    }
    for (int i = n - 1; i >= 0; --i) {
      sufCost[i] = sufCost[i + 1] + cost[i];
    }

    // DP
    auto dp = vector<int64_t>(n + 1);
    dp[0] = 0;
    for (int r = 1; r <= n; ++r) {
      dp[r] = INF;
      for (int l = 0; l < r; ++l) {
        int64_t delta = preNums[r] * (sufCost[l] - sufCost[r]) + k * sufCost[l];
        dp[r] = min(dp[r], dp[l] + delta);
      }
    }

    return dp.back();
  }
};
