// Source: https://leetcode.com/problems/total-appeal-of-a-string
// Title: Total Appeal of A String
// Difficulty: Hard
// Author: Mu Yang <http://muyang.pro>

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// The **appeal** of a string is the number of **distinct** characters found in the string.
//
// - For example, the appeal of `"abbca"` is `3` because it has `3` distinct characters: `'a'`, `'b'`, and `'c'`.
//
// Given a string `s`, return the **total appeal of all of its **substrings**.**
//
// A **substring** is a contiguous sequence of characters within a string.
//
// **Example 1:**
//
// ```
// Input: s = "abbca"
// Output: 28
// Explanation: The following are the substrings of "abbca":
// - Substrings of length 1: "a", "b", "b", "c", "a" have an appeal of 1, 1, 1, 1, and 1 respectively. The sum is 5.
// - Substrings of length 2: "ab", "bb", "bc", "ca" have an appeal of 2, 1, 2, and 2 respectively. The sum is 7.
// - Substrings of length 3: "abb", "bbc", "bca" have an appeal of 2, 2, and 3 respectively. The sum is 7.
// - Substrings of length 4: "abbc", "bbca" have an appeal of 3 and 3 respectively. The sum is 6.
// - Substrings of length 5: "abbca" has an appeal of 3. The sum is 3.
// The total sum is 5 + 7 + 7 + 6 + 3 = 28.
// ```
//
// **Example 2:**
//
// ```
// Input: s = "code"
// Output: 20
// Explanation: The following are the substrings of "code":
// - Substrings of length 1: "c", "o", "d", "e" have an appeal of 1, 1, 1, and 1 respectively. The sum is 4.
// - Substrings of length 2: "co", "od", "de" have an appeal of 2, 2, and 2 respectively. The sum is 6.
// - Substrings of length 3: "cod", "ode" have an appeal of 3 and 3 respectively. The sum is 6.
// - Substrings of length 4: "code" has an appeal of 4. The sum is 4.
// The total sum is 4 + 6 + 6 + 4 = 20.
// ```
//
// **Constraints:**
//
// - `1 <= s.length <= 10^5`
// - `s` consists of lowercase English letters.
//
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#include <algorithm>
#include <array>
#include <cstdint>
#include <iterator>
#include <random>
#include <string>

using namespace std;

// Count
//
// Instead of sum the distinct count for all substring,
// we compute the number of substrings that contains the given char.
//
// Now fix a char `c`. We want to find how many substrings contains `c`.
// It is easy to count the number of substrings NOT containing `c`.
// We first find the indices of `c` in the string.
// A substring without `c` must not cross these indices.
class Solution {
 public:
  long long appealSum(const string& s) {
    const int64_t n = s.size();

    int64_t sum = n * (n + 1) * 13;  // n(n+1)/2 * 26
    for (char c = 'a'; c <= 'z'; ++c) {
      int prev = 0;
      for (int i = 0; i <= n; ++i) {
        if (i == n || s[i] == c) {
          int64_t l = i - prev;
          sum -= l * (l + 1) / 2;
          prev = i + 1;
        }
      }
    }

    return sum;
  }
};

// Count
//
// Instead of 26 loops,
// we use an array of length 26 to store the previous indices.
class Solution2 {
 public:
  long long appealSum(const string& s) {
    const int64_t n = s.size();

    int64_t sum = n * (n + 1) * 13;  // n(n+1)/2 * 26

    auto prev = array<int, 26>();
    for (int i = 0; i < n; ++i) {
      int c = s[i] - 'a';
      int64_t l = i - prev[c];
      sum -= l * (l + 1) / 2;
      prev[c] = i + 1;
    }
    for (int c = 0; c < 26; ++c) {
      int64_t l = n - prev[c];
      sum -= l * (l + 1) / 2;
    }

    return sum;
  }
};

// Count
//
// We can count the substrings directly.
//
// Instead of count the number of substrings containing `c`,
// we only count the substrings that contains s[i] as the first `c`.
// With this specific constraint,
// each substring containing `c` is mapped to one index.
//
// Say we want to count for s[i]=c. Let p be the previous index of `c`.
// The range of the left end of such substrings is in (p, i];
// the range of the right end of such substrings is in [i, n);
class Solution3 {
 public:
  long long appealSum(const string& s) {
    const int64_t n = s.size();

    int64_t sum = 0;
    auto prev = array<int, 26>();
    prev.fill(-1);
    for (int i = 0; i < n; ++i) {
      int c = s[i] - 'a';
      sum += (int64_t)(i - prev[c]) * (n - i);
      prev[c] = i;
    }

    return sum;
  }
};
