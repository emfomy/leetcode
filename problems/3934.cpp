// Source: https://leetcode.com/problems/smallest-unique-subarray
// Title: Smallest Unique Subarray
// Difficulty: Hard
// Author: Mu Yang <http://muyang.pro>

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// You are given an integer array `nums`.
//
// Find the **minimum **length of a **subarray** that is **not** **identical** to any other **subarray** in `nums`.
//
// Return an integer denoting the **minimum possible length** of such a **subarray**.
//
// Two **subarrays** are considered identical if they have the same length and the same elements in corresponding positions.
//
// **Example 1:**
//
// ```
// Input: nums = [3,3,3]
// Output: 3
// Explanation:
// - Subarrays of length 1: `[3]` → appears 3 times
// - Subarrays of length 2: `[3, 3]` → appears 2 times
// - Subarrays of length 3: `[3, 3, 3]` → appears once
// The subarray `[3, 3, 3]` is unique, so the smallest unique subarray length is 3.
// ```
//
// **Example 2:**
//
// ```
// Input: nums = [2,1,2,3,3]
// Output: 1
// Explanation:
// Subarrays of length 1:
// - `[2]` → appears 2 times
// - `[1]` → appears once
// - `[3]` → appears 2 times
// The subarray `[1]` is unique, so the smallest unique subarray length is 1.
// ```
//
// **Example 3:**
//
// ```
// Input: nums = [1,1,2,2,1]
// Output: 2
// Explanation:
// Subarrays of length 1:
// - `[1]` → appears 3 times
// - `[2]` → appears 2 times
// Subarrays of length 2:
// - `[1, 1]` → appears once
// - `[1, 2]` → appears once
// - `[2, 2]` → appears once
// - `[2, 1]` → appears once
// There is at least one subarray of length 2 that is unique, so the smallest unique subarray length is 2.
// ```
//
// **Constraints:**
//
// - `1 <= nums.length <= 10^5`
// - `1 <= nums[i] <= 10^5`
//
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#include <algorithm>
#include <cstdint>
#include <unordered_map>
#include <unordered_set>
#include <vector>

using namespace std;

// Hash, O(n^2), TLE
//
// Compute the hash for each subarray.
class Solution {
  static constexpr int64_t modulo = 1e9 + 7;  // modulo
  static constexpr int64_t base = 13331;      // base

  inline int64_t mod(int64_t x) {  //
    return ((x % modulo) + modulo) % modulo;
  }

  struct Item {
    int len = 0;
    bool duped = false;
  };

 public:
  int smallestUniqueSubarray(const vector<int>& nums) {
    const int n = nums.size();

    // Compute hash
    auto seenMap = unordered_map<int64_t, Item>();  // hash -> len & unique
    for (int i = 0; i < n; ++i) {
      int64_t hash = 0;
      for (int j = i; j < n; ++j) {
        hash = mod(hash * base + nums[j]);

        // Check unique
        auto& seen = seenMap[hash];
        if (seen.len == 0) {
          seen.len = j - i + 1;
        } else {
          seen.duped = true;
        }
      }
    }

    // Find min
    int minLen = n;
    for (auto [_, item] : seenMap) {
      if (!item.duped) minLen = min(minLen, item.len);
    }

    return minLen;
  }
};

// Hash + Binary Search, O(nlogn)
//
// Use binary search on subarray length.
// For each length, use rolling hash to check uniqueness.
class Solution2 {
  static constexpr int64_t M = 1e9 + 7;  // modulo
  static constexpr int64_t B = 13331;    // base

  inline int64_t mod(int64_t x) {  //
    return ((x % M) + M) % M;
  }

 public:
  int smallestUniqueSubarray(const vector<int>& nums) {
    const int n = nums.size();

    // Helper
    auto seen = unordered_map<int64_t, int>();
    seen.reserve(n);
    const auto check = [this, n, &nums, &seen](int l) -> bool {
      seen.clear();

      // Init hash
      int64_t hash = 0;
      int64_t powB = 1;  // B^l
      for (int i = 0; i < l; ++i) {
        hash = mod(hash * B + nums[i]);
        powB = mod(powB * B);
      }
      ++seen[hash];

      // Loop, (j-l, j]
      for (int j = l; j < n; ++j) {
        // Add nums[j], remove nuns[j-l]
        hash = mod(hash * B + nums[j] - nums[j - l] * powB);
        ++seen[hash];
      }

      // Check
      return find_if(seen.cbegin(), seen.cend(), [](const auto& it) { return it.second == 1; }) != seen.cend();
    };

    // Binary Search
    // check(lo-1) = false, check(hi) = true.
    int lo = 1, hi = n;
    while (lo < hi) {
      int mid = lo + (hi - lo) / 2;
      if (check(mid)) {
        hi = mid;
      } else {
        lo = mid + 1;
      }
    }

    return hi;
  }
};
