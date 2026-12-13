// Source: https://leetcode.com/problems/ugly-number-iii
// Title: Ugly Number III
// Difficulty: Medium
// Author: Mu Yang <http://muyang.pro>

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// An **ugly number** is a positive integer that is divisible by `a`, `b`, or `c`.
//
// Given four integers `n`, `a`, `b`, and `c`, return the `n^th` **ugly number**.
//
// **Example 1:**
//
// ```
// Input: n = 3, a = 2, b = 3, c = 5
// Output: 4
// Explanation: The ugly numbers are 2, 3, 4, 5, 6, 8, 9, 10... The 3^rd is 4.
// ```
//
// **Example 2:**
//
// ```
// Input: n = 4, a = 2, b = 3, c = 4
// Output: 6
// Explanation: The ugly numbers are 2, 3, 4, 6, 8, 9, 10, 12... The 4^th is 6.
// ```
//
// **Example 3:**
//
// ```
// Input: n = 5, a = 2, b = 11, c = 13
// Output: 10
// Explanation: The ugly numbers are 2, 4, 6, 8, 10, 11, 12, 13... The 5^th is 10.
// ```
//
// **Constraints:**
//
// - `1 <= n, a, b, c <= 10^9`
// - `1 <= a * b * c <= 10^18`
// - It is guaranteed that the result will be in range `[1, 2 * 10^9]`.
//
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#include <cstdint>
#include <numeric>

using namespace std;

// Binary Search
//
// Let's compute the number of ugly numbers in [1, x].
// - x/a            numbers divisible by a;
// - x/b            numbers divisible by b;
// - x/c            numbers divisible by c;
// - x/lcm(a, b)    numbers divisible by a and b;
// - x/lcm(a, c)    numbers divisible by a and c;
// - x/lcm(b, c)    numbers divisible by b and c;
// - x/lcm(a, b, c) numbers divisible by all;
//
// The total numbers are
// x/a + x/b + x/c - x/lcm(a, b) - x/lcm(a, c) - x/lcm(b, c) + m/lcm(a, b, c).
class Solution {
 public:
  int nthUglyNumber(int n, int64_t a, int64_t b, int64_t c) {
    int64_t ab = lcm(a, b), ac = lcm(a, c), bc = lcm(b, c), abc = lcm(ab, c);

    const auto count = [=](int x) -> int {  //
      return x / a + x / b + x / c - x / ab - x / ac - x / bc + x / abc;
    };

    // Binary Search
    // count(lo-1) < n; count(hi) >= n
    int lo = 0, hi = 2e9;
    while (lo < hi) {
      int mid = lo + (hi - lo) / 2;
      if (count(mid) < n) {
        lo = mid + 1;
      } else {
        hi = mid;
      }
    }

    return lo;
  }
};
