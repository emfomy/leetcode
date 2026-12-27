// Source: https://leetcode.com/problems/longest-arithmetic-sequence-after-changing-at-most-one-element
// Title: Longest Arithmetic Sequence After Changing At Most One Element
// Difficulty: Medium
// Author: Mu Yang <http://muyang.pro>

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// You are given an integer array `nums`.
//
// A **subarray** is **arithmetic** if the difference between consecutive elements in the subarray is constant.
//
// You can replace **at most one** element in `nums` with any **integer**. Then, you select an arithmetic subarray from `nums`.
//
// Return an integer denoting the **maximum** length of the arithmetic subarray you can select.
//
// **Example 1:**
//
// ```
// Input: nums = [9,7,5,10,1]
// Output: 5
// Explanation:
// - Replace `nums[3] = 10` with 3. The array becomes `[9, 7, 5, 3, 1]`.
// - Select the subarray `[**9, 7, 5, 3, 1**]`, which is arithmetic because consecutive elements have a common difference of -2.
// ```
//
// **Example 2:**
//
// ```
// Input: nums = [1,2,6,7]
// Output: 3
// Explanation:
// - Replace `nums[0] = 1` with -2. The array becomes `[-2, 2, 6, 7]`.
// - Select the subarray `[**-2, 2, 6**, 7]`, which is arithmetic because consecutive elements have a common difference of 4.
// ```
//
// **Constraints:**
//
// - `4 <= nums.length <= 10^5`
// - `1 <= nums[i] <= 10^5`
//
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#include <climits>
#include <vector>

using namespace std;

// DP
//
// First compute the diff for nums.
// A subarray is valid iff all adjacent diffs are equal.
//
// Compute the longest prefix and suffix subarray of each index.
// Denote P[i] = longest subarray end at nums[i]
// Denote S[i] = longest subarray start at nums[i]
//
// Say we want to replace nums[i].
// The item nums[i] can be the first and last of the subarray;
// the longest subarray is P[i-1]+1 or S[i+1]+1.
// The item nums[i] can also be the center of the subarray
// if nums[i+1]-nums[i-1] = 2(nums[i-1]-nums[i-2]) = 2(nums[i+2]-nums[i+1]);
// the longest subarray is P[i-1] + S[i+1] + 1.
class Solution {
 public:
  int longestArithmetic(vector<int>& nums) {
    const int n = nums.size();

    auto prefix = vector<int>(n);
    auto suffix = vector<int>(n);

    // Prefix
    prefix[0] = 1;
    prefix[1] = 2;
    for (int i = 2; i < n; ++i) {
      if (nums[i] - nums[i - 1] == nums[i - 1] - nums[i - 2]) {
        prefix[i] = prefix[i - 1] + 1;
      } else {
        prefix[i] = 2;
      }
    }

    // Suffix
    suffix[n - 1] = 1;
    suffix[n - 2] = 2;
    for (int i = n - 3; i >= 0; --i) {
      if (nums[i + 1] - nums[i] == nums[i + 2] - nums[i + 1]) {
        suffix[i] = suffix[i + 1] + 1;
      } else {
        suffix[i] = 2;
      }
    }

    // Answer
    int ans = 2;                   // n = 2
    for (int i = 2; i < n; ++i) {  // extend to left
      ans = max(ans, prefix[i - 1] + 1);
    }
    for (int i = 0; i < n - 2; ++i) {  // extend to right
      ans = max(ans, suffix[i + 1] + 1);
    }
    for (int i = 2; i < n - 1; ++i) {  // extend to left (with single right)
      int diffM = nums[i + 1] - nums[i - 1];
      int diffL = nums[i - 1] - nums[i - 2];
      if (diffM == 2 * diffL) {
        ans = max(ans, prefix[i - 1] + 2);
      }
    }
    for (int i = 1; i < n - 2; ++i) {  // extend to right (with single left)
      int diffM = nums[i + 1] - nums[i - 1];
      int diffR = nums[i + 2] - nums[i + 1];
      if (diffM == 2 * diffR) {
        ans = max(ans, suffix[i + 1] + 2);
      }
    }
    for (int i = 2; i < n - 2; ++i) {  // extend to both side
      int diffM = nums[i + 1] - nums[i - 1];
      int diffL = nums[i - 1] - nums[i - 2];
      int diffR = nums[i + 2] - nums[i + 1];
      if (diffM == 2 * diffL && diffM == 2 * diffR) {
        ans = max(ans, prefix[i - 1] + suffix[i + 1] + 1);
      }
    }

    return ans;
  }
};
