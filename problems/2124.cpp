// Source: https://leetcode.com/problems/check-if-all-as-appears-before-all-bs
// Title: Check if All A's Appears Before All B's
// Difficulty: Easy
// Author: Mu Yang <http://muyang.pro>

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Given a string `s` consisting of **only** the characters `'a'` and `'b'`, return `true` if **every** `'a'` appears before **every** `'b'` in the string. Otherwise, return `false`.
//
// **Example 1:**
//
// ```
// Input: s = "aaabbb"
// Output: true
// Explanation:
// The 'a's are at indices 0, 1, and 2, while the 'b's are at indices 3, 4, and 5.
// Hence, every 'a' appears before every 'b' and we return true.
// ```
//
// **Example 2:**
//
// ```
// Input: s = "abab"
// Output: false
// Explanation:
// There is an 'a' at index 2 and a 'b' at index 1.
// Hence, not every 'a' appears before every 'b' and we return false.
// ```
//
// **Example 3:**
//
// ```
// Input: s = "bbb"
// Output: true
// Explanation:
// There are no 'a's, hence, every 'a' appears before every 'b' and we return true.
// ```
//
// **Constraints:**
//
// - `1 <= s.length <= 100`
// - `s[i]` is either `'a'` or `'b'`.
//
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#include <algorithm>
#include <string>

using namespace std;

class Solution {
 public:
  bool checkString(const string &s) {
    // Find first B
    auto itB = find(s.cbegin(), s.cend(), 'b');

    // Find first A after that B
    auto itA = find(itB, s.cend(), 'a');

    // Such A should not exist
    return itA == s.cend();
  }
};

// Check sorted
class Solution2 {
 public:
  bool checkString(const string &s) {
    return is_sorted(s.cbegin(), s.cend());  //
  }
};
