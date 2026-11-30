// Source: https://leetcode.com/problems/stone-removal-game
// Title: Stone Removal Game
// Difficulty: Easy
// Author: Mu Yang <http://muyang.pro>

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Alice and Bob are playing a game where they take turns removing stones from a pile, with Alice going first.
//
// - Alice starts by removing **exactly** 10 stones on her first turn.
// - For each subsequent turn, each player removes **exactly** 1 fewer** **stone** **than the previous opponent.
//
// The player who cannot make a move loses the game.
//
// Given a positive integer `n`, return `true` if Alice wins the game and `false` otherwise.
//
// **Example 1:**
//
// ```
// Input: n = 12
// Output: true
// Explanation:
// - Alice removes 10 stones on her first turn, leaving 2 stones for Bob.
// - Bob cannot remove 9 stones, so Alice wins.
// ```
//
// **Example 2:**
//
// ```
// Input: n = 1
// Output: false
// Explanation:
// - Alice cannot remove 10 stones, so Alice loses.
// ```
//
// **Constraints:**
//
// - `1 <= n <= 50`
//
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#include <vector>

using namespace std;

// Simulation
class Solution {
 public:
  bool canAliceWin(int n) {
    int take = 10;
    while (n >= take) {
      n -= (take--);
    }
    return (10 - take) % 2 != 0;
  }
};

// Math
//
// Say the game last k steps; 0 <= k <= 10.
// Total stones are
// 10 + 9 + ... + 10-k+1
// = (10+(10-k+1))*k/2 = k(21-k)/2 <= n
// => k(21-k) <= 2n
// => k^2 - 21k + 2n >= 0
// Solve the equation, two roots are (21 +- sqrt(441-8n))/2
// Therefore k <= (21-sqrt(...))/2 or k >= (21+sqrt(...))/2
//
// Note that 21/2 = 10.5 > 10, the larger root is greater than the valid range [0, 10].
// Therefore k <= (21-sqrt(...))/2.
class Solution2 {
 public:
  bool canAliceWin(int n) {
    int k = (21 - sqrt(441 - 8 * n)) / 2;
    return k % 2 != 0;
  }
};

// Lookup Table
class Solution3 {
  // f[k] = k*(21-k)/2, k = 0..10
  static constexpr int f[] = {0, 10, 19, 27, 34, 40, 45, 49, 52, 54, 55};

 public:
  bool canAliceWin(int n) {  //
    return int(upper_bound(f, f + 11, n) - f) % 2 == 0;
  }
};

// Lookup Table
class Solution4 {
  static constexpr bool ans[] = {
      0,                             // unused
      0, 0, 0, 0, 0, 0, 0, 0, 0, 1,  //
      1, 1, 1, 1, 1, 1, 1, 1, 0, 0,  //
      0, 0, 0, 0, 0, 0, 1, 1, 1, 1,  //
      1, 1, 1, 0, 0, 0, 0, 0, 0, 1,  //
      1, 1, 1, 1, 0, 0, 0, 0, 1, 1   //
  };

 public:
  bool canAliceWin(int n) {  //
    return ans[n];
  }
};

// Lookup Table
class Solution5 {
 public:
  bool canAliceWin(int n) {  //
    return (0x61f03f807fc00 >> n) & 1;
  }
};
