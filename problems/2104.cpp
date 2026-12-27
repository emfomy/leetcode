// Source: https://leetcode.com/problems/sum-of-subarray-ranges
// Title: Sum of Subarray Ranges
// Difficulty: Medium
// Author: Mu Yang <http://muyang.pro>

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// You are given an integer array `nums`. The **range** of a subarray of `nums` is the difference between the largest and smallest element in the subarray.
//
// Return the **sum of all** subarray ranges of `nums`.
//
// A subarray is a contiguous **non-empty** sequence of elements within an array.
//
// **Example 1:**
//
// ```
// Input: nums = [1,2,3]
// Output: 4
// Explanation: The 6 subarrays of nums are the following:
// [1], range = largest - smallest = 1 - 1 = 0
// [2], range = 2 - 2 = 0
// [3], range = 3 - 3 = 0
// [1,2], range = 2 - 1 = 1
// [2,3], range = 3 - 2 = 1
// [1,2,3], range = 3 - 1 = 2
// So the sum of all ranges is 0 + 0 + 0 + 1 + 1 + 2 = 4.```
//
// **Example 2:**
//
// ```
// Input: nums = [1,3,3]
// Output: 4
// Explanation: The 6 subarrays of nums are the following:
// [1], range = largest - smallest = 1 - 1 = 0
// [3], range = 3 - 3 = 0
// [3], range = 3 - 3 = 0
// [1,3], range = 3 - 1 = 2
// [3,3], range = 3 - 3 = 0
// [1,3,3], range = 3 - 1 = 2
// So the sum of all ranges is 0 + 0 + 0 + 2 + 0 + 2 = 4.
// ```
//
// **Example 3:**
//
// ```
// Input: nums = [4,-2,-3,4,1]
// Output: 59
// Explanation: The sum of all subarray ranges of nums is 59.
// ```
//
// **Constraints:**
//
// - `1 <= nums.length <= 1000`
// - `-10^9 <= nums[i] <= 10^9`
//
// **Follow-up:** Could you find a solution with `O(n)` time complexity?
//
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#include <algorithm>
#include <functional>
#include <vector>

using namespace std;

// Brute-Force, O(n^2)
//
// Loop through all subarrays.
class Solution {
 public:
  long long subArrayRanges(const vector<int>& nums) {
    const int n = nums.size();

    // [l, r] subarray
    long long ans = 0;
    for (int l = 0; l < n; ++l) {
      int minNum = nums[l], maxNum = nums[l];
      for (int r = l + 1; r < n; ++r) {
        minNum = min(minNum, nums[r]);
        maxNum = max(maxNum, nums[r]);
        ans += maxNum - minNum;
      }
    }

    return ans;
  }
};

// Divide & Conquer; Avg O(nlogn); Worst O(n^2)
//
// The answer is sum_[subarr] max(subarr) - min(subarr).
// We can rewrite it as sum_[subarr] max(subarr) - sum_[subarr] min(subarr).
// Now the problem becomes two subproblems.
// We focus on the max problem first (the other one is similar).
//
// Next we use a different perspective to solve it:
// Given a number, how many subarrays have this number as max.
//
// We first find the max number in the whole array.
// Say the max is at i.
// Then all subarrays cross i are our targets.
// The left point has (i+1) cases, and the right point has (n-i) cases.
// The total number of subarrays is (i+1)*(n-i),
// and they contribute nums[i]*(i+1)*(n-i) to the final sum.
//
// The number i divide the array into two subarrays:
// L: [0, i), R: (i, n).
// We do the same in these subarrays.
class Solution2 {
  using Iter = vector<int>::const_iterator;

 public:
  long long subArrayRanges(const vector<int>& nums) {  //
    return sumExtreme(nums, less()) - sumExtreme(nums, greater());
  }

 private:
  template <typename Comp>
  long long sumExtreme(const vector<int>& nums, Comp comp) {
    long long sum = 0;
    auto st = vector<pair<Iter, Iter>>();

    st.push_back({nums.cbegin(), nums.cend()});
    while (!st.empty()) {
      auto [l, r] = st.back();
      st.pop_back();

      Iter i = max_element(l, r, comp);
      sum += (long long)(*i) * (i - l + 1) * (r - i);

      if (l < i) st.push_back({l, i});
      if (i + 1 < r) st.push_back({i + 1, r});
    }

    return sum;
  }
};

// Next Greater Element (Monotonic Stack); O(n)
//
// Back to this problem:
// Given a number, how many subarrays have this number as max.
// Instead of D&C, we can solve this directly.
//
// Fix a number nums[i].
// We first scan left until a number nums[l] >= nums[i].
// Therefore the subarray can extend left until l.
// Similarly, find nums[r] > nums[i] to the right.
// Note that we use different inequality to deal with duplicated number.
// The number of subarrays for this number is (i-l)(r-i),
// and they contribute nums[i](i-l)(r-i) to the final sum.
//
// To find r efficiently,
// we use monotonic stack to find the next greater element in O(n).
// Similary, we can find next/previous greater/less elements respectively.
class Solution3 {
 public:
  long long subArrayRanges(const vector<int>& nums) {  //
    return sumExtreme(nums, less()) - sumExtreme(nums, greater());
  }

 private:
  template <typename Comp>
  long long sumExtreme(const vector<int>& nums, Comp comp) {
    const int n = nums.size();

    auto rights = vector<int>(n, n);  // default to n for numbers without next greater
    auto lefts = vector<int>(n, -1);  // default to -1 for numbers without previous greater

    // Next GT
    auto st = vector<int>();
    st.reserve(n);
    for (int r = 0; r < n; ++r) {
      while (!st.empty() && comp(nums[st.back()], nums[r])) {
        int i = st.back();
        st.pop_back();
        rights[i] = r;
      }
      st.push_back(r);
    }

    // Previous GTE
    st.clear();
    for (int l = n - 1; l >= 0; --l) {
      while (!st.empty() && !comp(nums[l], nums[st.back()])) {
        int i = st.back();
        st.pop_back();
        lefts[i] = l;
      }
      st.push_back(l);
    }

    // Loop and sum
    long long sum = 0;
    for (int i = 0; i < n; ++i) {
      sum += (long long)(nums[i]) * (i - lefts[i]) * (rights[i] - i);
    }
    return sum;
  }
};
