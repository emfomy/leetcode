// Source: https://leetcode.com/problems/longest-non-decreasing-subarray-after-replacing-at-most-one-element
// Title: Longest Non-Decreasing Subarray After Replacing at Most One Element
// Difficulty: Medium
// Author: Mu Yang <http://muyang.pro>

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// You are given an integer array `nums`.
//
// You are allowed to replace **at most** one element in the array with any other integer value of your choice.
//
// Return the length of the **longest non-decreasing <button>subarray</button>** that can be obtained after performing at most one replacement.
//
// An array is said to be **non-decreasing** if each element is greater than or equal to its previous one (if it exists).
//
// **Example 1:**
//
// ```
// Input: nums = [1,2,3,1,2]
// Output: 4
// Explanation:
// Replacing `nums[3] = 1` with 3 gives the array [1, 2, 3, 3, 2].
// The longest non-decreasing subarray is [1, 2, 3, 3], which has a length of 4.
// ```
//
// **Example 2:**
//
// ```
// Input: nums = [2,2,2,2,2]
// Output: 5
// Explanation:
// All elements in `nums` are equal, so it is already non-decreasing and the entire `nums` forms a subarray of length 5.
// ```
//
// **Constraints:**
//
// - `1 <= nums.length <= 10^5`
// - `-10^9 <= nums[i] <= 10^9`
//
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#include <climits>
#include <vector>

using namespace std;

// DP
//
// First compute the longest prefix and suffix subarray of each index.
// Denote P[i] = longest nums[?:i+1]
// Denote S[i] = longest nums[i:?]
//
// Next use above number to for the replaced one.
// Say we want to replace nums[i].
// The item nums[i] can be the first and last of the subarray;
// the longest subarray is P[i-1]+1 or S[i+1]+1.
// The item nums[i] can also be the center of the subarray if nums[i-1] <= nums[i+1];
// the longest subarray is P[i-1] + S[i+1] + 1.
class Solution {
 public:
  int longestSubarray(const vector<int>& nums) {
    const int n = nums.size();

    auto prefix = vector<int>(n);
    auto suffix = vector<int>(n);

    // Prefix
    prefix[0] = 1;
    for (int i = 1; i < n; ++i) {
      if (nums[i] >= nums[i - 1]) {
        prefix[i] = prefix[i - 1] + 1;
      } else {
        prefix[i] = 1;
      }
    }

    // Suffix
    suffix[n - 1] = 1;
    for (int i = n - 2; i >= 0; --i) {
      if (nums[i] <= nums[i + 1]) {
        suffix[i] = suffix[i + 1] + 1;
      } else {
        suffix[i] = 1;
      }
    }

    // Answer
    int ans = 1;                   // n = 1
    for (int i = 1; i < n; ++i) {  // extend to left
      ans = max(ans, prefix[i - 1] + 1);
    }
    for (int i = 0; i < n - 1; ++i) {  // extend to right
      ans = max(ans, suffix[i + 1] + 1);
    }
    for (int i = 1; i < n - 1; ++i) {  // extend to both side
      if (nums[i - 1] <= nums[i + 1]) {
        ans = max(ans, prefix[i - 1] + suffix[i + 1] + 1);
      }
    }

    return ans;
  }
};

// DP
//
// Use four DP.
//
// A[i] is the value without replacing.
// B[i] is the value with replacing the last item.
// C[i] is the subarray with only item-i and replaced.
// D[i] is the value with replacing (but not replace the last item).
// The last value is nums[i] for A & D,
//                is nums[i-1] for B,
//                is -INF for C.
//
// A[i] = A[i-1]+1 (if nums[i] >= nums[i-1]);
//      = 1        (otherwise)
// B[i] = A[i-1]+1
// C[i] = 1
// D[i] = max(
//          D[i-1]+1 (if nums[i] >= nums[i-1])
//          C[i-1]+1 (no condition)
//          B[i-1]+1 (if nums[i] >= nums[i-2])
//        )
//
// Note:
// Define D[i] = 0 if the condition is invalid.
// Define nums[i] = -inf for all i < 0.
class Solution2 {
 public:
  int longestSubarray(const vector<int>& nums) {
    int ans = 0;
    int a = 0, b = 0, c = 0, d = 0;
    int prev1 = INT_MIN, prev2 = INT_MIN;
    for (const int curr : nums) {
      // Update DP
      d = max({(curr >= prev1) ? d + 1 : 0, c + 1, (curr >= prev2) ? b + 1 : 0});
      c = 1;
      b = a + 1;
      a = (curr >= prev1) ? a + 1 : 1;
      ans = max({ans, a, b, c, d});

      // Update item
      prev2 = prev1;
      prev1 = curr;
    }

    return ans;
  }
};
