// Source: https://leetcode.com/problems/bulb-switcher-ii
// Title: Bulb Switcher II
// Difficulty: Medium
// Author: Mu Yang <http://muyang.pro>

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// There is a room with `n` bulbs labeled from `1` to `n` that all are turned on initially, and **four buttons** on the wall. Each of the four buttons has a different functionality where:
//
// - **Button 1:** Flips the status of all the bulbs.
// - **Button 2:** Flips the status of all the bulbs with even labels (i.e., `2, 4, ...`).
// - **Button 3:** Flips the status of all the bulbs with odd labels (i.e., `1, 3, ...`).
// - **Button 4:** Flips the status of all the bulbs with a label `j = 3k + 1` where `k = 0, 1, 2, ...` (i.e., `1, 4, 7, 10, ...`).
//
// You must make **exactly** `presses` button presses in total. For each press, you may pick **any** of the four buttons to press.
//
// Given the two integers `n` and `presses`, return the number of **different possible statuses** after performing all `presses` button presses.
//
// **Example 1:**
//
// ```
// Input: n = 1, presses = 1
// Output: 2
// Explanation: Status can be:
// - [off] by pressing button 1
// - [on] by pressing button 2
// ```
//
// **Example 2:**
//
// ```
// Input: n = 2, presses = 1
// Output: 3
// Explanation: Status can be:
// - [off, off] by pressing button 1
// - [on, off] by pressing button 2
// - [off, on] by pressing button 3
// ```
//
// **Example 3:**
//
// ```
// Input: n = 3, presses = 1
// Output: 4
// Explanation: Status can be:
// - [off, off, off] by pressing button 1
// - [on, off, on] by pressing button 2
// - [off, on, off] by pressing button 3
// - [off, on, on] by pressing button 4
// ```
//
// **Constraints:**
//
// - `1 <= n <= 1000`
// - `0 <= presses <= 1000`
//
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#include <algorithm>
using namespace std;

// Math
//
// Pressing any button twice does nothing.
// That is, each button is a vector over GF(2),
// and the result only depends on the parity of presses.
//
// We use B1 B2 B3 B4 for the four buttons.
//
// Note that B1 = B2+B3.
// Therefore, the rank is at most 3;
// that is, there are at most 8 possible cases.
//
// Here are all the possible cases for the first 3 bulbs:
// bulbs: 1 2 3
//        x x x = no-op = B#+B#
//        x x o =         B3+B4
//        x o x = B2    = B1+B3
//        x o o =         B1+B4
//        o x x = B4
//        o x o = B3    = B1+B2
//        o o x =         B2+B4
//        o o o = B1    = B2+B3
//
// All 8 cases are distinct,
// so B2, B3, B4 are linearly independent (for n >= 3),
// and the rank is exactly 3.
//
// Now let's talk about the special cases. (Denote `presses` as p).
// When p = 0 => ans = 1.
// When n = 1, B1=B3=B4, and B2 is useless => ans = 2.
// When n = 2, B3=B4; when p = 1 => ans = 3 (see above cases);
//                    when p > 1 => ans = 4 (see above cases).
//
// When n > 2; when p = 1 => ans = 4 (see above cases);
//             when p = 2 => ans = 7 (all except B4 alone);
//             when p > 2 => ans = 8 (replace B1 by B2+B3 to fix parity, and pad with B#+B#).
class Solution {
 public:
  int flipLights(int n, int presses) {
    if (presses == 0) return 1;
    if (n == 1) return 2;
    if (n == 2) return (presses == 1) ? 3 : 4;
    return (presses == 1) ? 4 : (presses == 2) ? 7 : 8;
  }
};

// Math + Lookup Table
class Solution2 {
 public:
  int flipLights(int n, int presses) {
    static constexpr int ans[3][4] = {
        {1, 2, 2, 2},  // n = 1
        {1, 3, 4, 4},  // n = 2
        {1, 4, 7, 8},  // n > 2
    };
    return ans[min(n, 3) - 1][min(presses, 3)];
  }
};
