// Source: https://leetcode.com/problems/minimum-score-by-changing-two-elements
// Title: Minimum Score by Changing Two Elements
// Difficulty: Medium
// Author: Mu Yang <http://muyang.pro>

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// You are given an integer array `nums`.
//
// - The **low** score of `nums` is the **minimum** absolute difference between any two integers.
// - The **high** score of `nums` is the **maximum** absolute difference between any two integers.
// - The **score** of `nums` is the sum of the **high** and **low** scores.
//
// Return the **minimum score** after **changing two elements** of `nums`.
//
// **Example 1:**
//
// ```
// Input: nums = [1,4,7,8,5]
// Output: 3
// Explanation:
// - Change `nums[0]` and `nums[1]` to be 6 so that `nums` becomes [6,6,7,8,5].
// - The low score is the minimum absolute difference: |6 - 6| = 0.
// - The high score is the maximum absolute difference: |8 - 5| = 3.
// - The sum of high and low score is 3.
// ```
//
// **Example 2:**
//
// ```
// Input: nums = [1,4,3]
// Output: 0
// Explanation:
// - Change `nums[1]` and `nums[2]` to 1 so that `nums` becomes [1,1,1].
// - The sum of maximum absolute difference and minimum absolute difference is 0.
// ```
//
// **Constraints:**
//
// - `3 <= nums.length <= 10^5`
// - `1 <= nums[i] <= 10^9`
//
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#include <algorithm>
#include <vector>

using namespace std;

// Sort
//
// The low score is always zero after changing,
// since we can make the changed number to any other number.
//
// Now we focus at the high score.
// Assume that there are at least 4 numbers.
// Denote the smallest 3 numbers as a < b < c,
// and the largest 3 numbers d < e < f. (b, c and d, e might have overlap)
//
// The possible changes are:
// a & f: high score becomes e-b.
// a & b: high score becomes f-c.
// e & f: high score becomes d-a.
// Therefore the minimized sum is the minimal of these three.
//
// For array shorter than 4, the sum is 0.
class Solution {
 public:
  int minimizeSum(vector<int>& nums) {
    const int n = nums.size();
    if (n < 4) return 0;

    sort(nums.begin(), nums.end());
    int a = nums[0], b = nums[1], c = nums[2];
    int d = nums[n - 3], e = nums[n - 2], f = nums[n - 1];

    return min({d - a, e - b, f - c});
  }
};

// Partial Sort
class Solution2 {
 public:
  int minimizeSum(vector<int>& nums) {
    if (nums.size() < 4) return 0;

    // Smallest
    partial_sort(nums.begin(), nums.begin() + 3, nums.end());
    int a = nums[0], b = nums[1], c = nums[2];

    // Largest
    partial_sort(nums.begin(), nums.begin() + 3, nums.end(), greater());
    int f = nums[0], e = nums[1], d = nums[2];

    return min({d - a, e - b, f - c});
  }
};
