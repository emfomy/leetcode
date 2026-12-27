// Source: https://leetcode.com/problems/toggle-light-bulbs
// Title: Toggle Light Bulbs
// Difficulty: Easy
// Author: Mu Yang <http://muyang.pro>

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// You are given an array `bulbs` of integers between 1 and 100.
//
// There are 100 light bulbs numbered from 1 to 100. All of them are switched off initially.
//
// For each element `bulbs[i]` in the array `bulbs`:
//
// - If the `bulbs[i]^th` light bulb is currently off, switch it on.
// - Otherwise, switch it off.
//
// Return the list of integers denoting the light bulbs that are on in the end, **sorted** in **ascending** order. If no bulb is on, return an empty list.
//
// **Example 1:**
//
// ```
// Input: bulbs = [10,30,20,10]
// Output: [20,30]
// Explanation:
// - The `bulbs[0] = 10^th` light bulb is currently off. We switch it on.
// - The `bulbs[1] = 30^th` light bulb is currently off. We switch it on.
// - The `bulbs[2] = 20^th` light bulb is currently off. We switch it on.
// - The `bulbs[3] = 10^th` light bulb is currently on. We switch it off.
// - In the end, the 20^th and the 30^th light bulbs are on.
// ```
//
// **Example 2:**
//
// ```
// Input: bulbs = [100,100]
// Output: []
// Explanation:
// - The `bulbs[0] = 100^th` light bulb is currently off. We switch it on.
// - The `bulbs[1] = 100^th` light bulb is currently on. We switch it off.
// - In the end, no light bulb is on.
// ```
//
// **Constraints:**
//
// - `1 <= bulbs.length <= 100`
// - `1 <= bulbs[i] <= 100`
//
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#include <array>
#include <vector>

using namespace std;

class Solution {
 public:
  vector<int> toggleLightBulbs(const vector<int>& bulbs) {
    auto lights = array<bool, 101>();
    for (int bulb : bulbs) {
      lights[bulb] = !lights[bulb];
    }

    auto ans = vector<int>();
    ans.reserve(100);
    for (int bulb = 1; bulb <= 100; ++bulb) {
      if (lights[bulb]) ans.push_back(bulb);
    }

    return ans;
  }
};

// Sort + Group Counting
class Solution2 {
 public:
  vector<int> toggleLightBulbs(vector<int>& bulbs) {
    const int n = bulbs.size();
    sort(bulbs.begin(), bulbs.end());

    int idx = 0;  // solution index
    for (int i = 0, j = 0; i < n; i = j) {
      while (j < n && bulbs[j] == bulbs[i]) ++j;  // find equal range
      if ((j - i) % 2) bulbs[idx++] = bulbs[i];   // copy
    }
    bulbs.resize(idx);

    return std::move(bulbs);
  }
};
