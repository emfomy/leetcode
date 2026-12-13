// Source: https://leetcode.com/problems/subsequence-after-one-replacement
// Title: Subsequence After One Replacement
// Difficulty: Medium
// Author: Mu Yang <http://muyang.pro>

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// You are given two strings `s` and `t` consisting of lowercase English letters.
//
// You may choose **at most** one index in `s` and replace the character at that index with any lowercase English letter.
//
// Return `true` if it is possible to make `s` a **subsequence** of `t`; otherwise, return `false`.
//
// **Example 1:**
//
// ```
// Input: s = "cat", t = "chat"
// Output: true
// Explanation:
// - Replace `s[1]` from `'a'` to `'h'`. The resulting string is `"cht"`.
// - `"cht"` is a subsequence of `"chat"` because we can match `'c'`, `'h'`, and `'t'` in order.
// ```
//
// **Example 2:**
//
// ```
// Input: s = "plane", t = "apple"
// Output: false
// Explanation:
// - The characters `'p'`, `'l'`, and `'e'` can be matched in `t`, but the remaining characters cannot be matched while preserving the required order.
// - Even after replacing any one character in `s`, it is impossible to make `s` a subsequence of `t`.
// ```
//
// **Constraints:**
//
// - `1 <= s.length, t.length <= 10^5`
// - `s` and `t` consist only of lowercase English letters.
//
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#include <string>
#include <vector>

using namespace std;

// DP
//
// Use DP to find the prefix and suffix subsequence.
// Let P[i]=j if s[:j] is a subsequence of t[:i]
// Let S[i]=j if s[j:] is a subsequence of t[i:].
//
// Assume that it is possible.
// Say we replace s[j], and it maps to t[i].
// Therefore, s[:j] must be a subsequence of t[:i],
// and s[j+1:] must be a subsequence of t[i+1:].
//
// Therefore, we can check this by comparing P and S.
// More precisely, find an i such that P[i] >= S[i+1]-1.
class Solution {
 public:
  bool canMakeSubsequence(const string& s, const string& t) {
    const int m = s.size(), n = t.size();
    if (n < m) return false;

    auto pre = vector<int>(n + 1);
    auto suf = vector<int>(n + 1);

    // Prefix
    pre[0] = 0;
    for (int i = 0, j = 0; i < n; ++i) {
      if (j < m && t[i] == s[j]) ++j;
      pre[i + 1] = j;
    }

    // Suffix
    suf[n] = m;
    for (int i = n - 1, j = m - 1; i >= 0; --i) {
      if (j >= 0 && t[i] == s[j]) --j;
      suf[i] = j + 1;
    }

    // Check answer
    for (int i = 0; i < n; ++i) {
      if (pre[i] >= suf[i + 1] - 1) return true;
    }

    return false;
  }
};

// DP
//
// Let DP0[i]=j if s[:j] is a subsequence of t[:i].
// Let DP1[i]=j if s[:j] is a subsequence of t[:i] with changing a letter.
//
// DP0[0] = 0, DP1[0] = 0.
// DP0[i] = DP0[i-1]+1                  if the last letter matches.
// DP0[i] = DP0[i-1]                    if the last letter doesn't match.
// DP1[i] = max(DP1[i-1]+1, DP0[i-1]+1) if the last letter matches.
// DP1[i] = max(DP1[i-1],   DP0[i-1]+1) if the last letter doesn't match.
class Solution2 {
 public:
  bool canMakeSubsequence(const string& s, const string& t) {
    const int m = s.size(), n = t.size();
    if (n < m) return false;

    // DP
    int dp0 = 0, dp1 = 0;
    for (int i = 0; i < n; ++i) {
      dp1 = max(dp1 + (dp1 < m && s[dp1] == t[i]), dp0 + 1);
      dp0 = dp0 + (dp0 < m && s[dp0] == t[i]);
    }
    return dp1 >= m;
  }
};
