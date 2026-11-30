// Source: https://leetcode.com/problems/maximum-subarray-with-equal-products
// Title: Maximum Subarray With Equal Products
// Difficulty: Easy
// Author: Mu Yang <http://muyang.pro>

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// You are given an array of **positive** integers `nums`.
//
// An array `arr` is called **product equivalent** if `prod(arr) == lcm(arr) * gcd(arr)`, where:
//
// - `prod(arr)` is the product of all elements of `arr`.
// - `gcd(arr)` is the <button>GCD</button> of all elements of `arr`.
// - `lcm(arr)` is the <button>LCM</button> of all elements of `arr`.
//
// Return the length of the **longest** **product equivalent** <button>subarray</button> of `nums`.
//
// **Example 1:**
//
// ```
// Input: nums = [1,2,1,2,1,1,1]
// Output: 5
// Explanation:
// The longest product equivalent subarray is `[1, 2, 1, 1, 1]`, where`prod([1, 2, 1, 1, 1]) = 2`,`gcd([1, 2, 1, 1, 1]) = 1`, and`lcm([1, 2, 1, 1, 1]) = 2`.
// ```
//
// **Example 2:**
//
// ```
// Input: nums = [2,3,4,5,6]
// Output: 3
// Explanation:
// The longest product equivalent subarray is `[3, 4, 5].`
// ```
//
// **Example 3:**
//
// ```
// Input: nums = [1,2,3,1,4,5,1]
// Output: 5
// ```
//
// **Constraints:**
//
// - `2 <= nums.length <= 100`
// - `1 <= nums[i] <= 10`
//
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#include <algorithm>
#include <array>
#include <bitset>
#include <climits>
#include <cstdint>
#include <numeric>
#include <vector>

using namespace std;

// Math, O(n^2logM), M = max num = 10
//
// Note that gcd(a, b) * lcm(a, b) = a * b.
// Say g = gcd(a, b), then a = gx, b = gy, gcd(x, y) = 1.
// Then lcm(a, b) = g * lcm(x, y) = gxy => gcd * lcm = g^2xy = ab.
//
// Let arr be a array with len(arr) >= 3.
// Let g = gcd(arr), l = lcm(arr), q = prod(arr)
// Then for each prime p, (denote p[x] be the prime count of p in x)
// p[g] = min(p[x]) for all x in arr;
// p[l] = max(p[x]) for all x in arr;
// p[q] = sum(p[x]) for all x in arr.
//
// Therefore, p[g * l] = min(p[x]) + max(p[x]) <= sum(p[x]);
// the equality hold iff. all p[x] are 0 except for the max one.
class Solution {
 public:
  int maxLength(const vector<int>& nums) {
    const int n = nums.size();

    int maxLen = 2;  // at least 2 since prod = gcd * lcm for size = 2
    for (int i = 0; i < n; ++i) {
      int64_t prodVal = nums[i];
      int64_t gcdVal = nums[i];
      int64_t lcmVal = nums[i];
      for (int j = i + 1; j < n; ++j) {
        const int num = nums[j];
        prodVal = prodVal * num;
        gcdVal = gcd(gcdVal, num);
        lcmVal = lcm(lcmVal, num);

        if (prodVal != gcdVal * lcmVal) break;
        maxLen = max(maxLen, j - i + 1);
      }
    }

    return maxLen;
  }
};

// Math + Bit Mask, O(n^2)
//
// From above, for any array with len(arr) >= 3,
// we know that prod = gcd * lcm iff. all p[x] are 0 except for the max one
// iff. all x are coprimes.
//
// Instead of computing the prod, gcd, lcm,
// Prime factorize the number and check the primes.
class Solution2 {
  using Prime = uint8_t;  // contains primes 2, 3, 5, 7

  static constexpr Prime primes[] = {
      0,       //
      0b0000,  //
      0b0001,  //
      0b0010,  //
      0b0001,  //
      0b0100,  //
      0b0011,  //
      0b1000,  //
      0b0001,  //
      0b0010,  //
      0b0101,  //
  };

 public:
  int maxLength(const vector<int>& nums) {
    const int n = nums.size();

    int maxLen = 2;
    for (int i = 0; i < n; ++i) {
      Prime seen = 0;

      for (int j = i; j < n; ++j) {
        const Prime num = primes[nums[j]];

        // Contains common prime i.e. not coprime
        if (seen & num) break;

        // Update
        seen |= num;
        maxLen = max(maxLen, j - i + 1);
      }
    }

    return maxLen;
  }
};

// Math + Sliding Window, O(n)
class Solution3 {
  struct Prime : array<int, 4> {  // contains primes 2, 3, 5, 7
    Prime& operator+=(const Prime& other) {
      (*this)[0] += other[0];
      (*this)[1] += other[1];
      (*this)[2] += other[2];
      (*this)[3] += other[3];
      return *this;
    }

    Prime& operator-=(const Prime& other) {
      (*this)[0] -= other[0];
      (*this)[1] -= other[1];
      (*this)[2] -= other[2];
      (*this)[3] -= other[3];
      return *this;
    }

    bool overlaps(const Prime& other) const {
      return (((*this)[0] != 0) && (other[0] != 0)) ||  //
             (((*this)[1] != 0) && (other[1] != 0)) ||  //
             (((*this)[2] != 0) && (other[2] != 0)) ||  //
             (((*this)[3] != 0) && (other[3] != 0));
    }
  };

  static constexpr Prime primes[] = {
      {},            //
      {0, 0, 0, 0},  //
      {1, 0, 0, 0},  //
      {0, 1, 0, 0},  //
      {1, 0, 0, 0},  //
      {0, 0, 1, 0},  //
      {1, 1, 0, 0},  //
      {0, 0, 0, 1},  //
      {1, 0, 0, 0},  //
      {0, 1, 0, 0},  //
      {1, 0, 1, 0},  //
  };

 public:
  int maxLength(const vector<int>& nums) {
    const int n = nums.size();

    int maxLen = 2;

    // window [i, j]
    int i = 0;
    Prime window = {};
    for (int j = 0; j < n; ++j) {
      const Prime num = primes[nums[j]];

      // Contains common prime i.e. not coprime => shrink the window
      while (window.overlaps(num)) window -= primes[nums[i++]];

      // Update
      window += num;
      maxLen = max(maxLen, j - i + 1);
    }

    return maxLen;
  }
};

// Math + Sliding Window + Bit Mask, O(n)
//
// Use XOR with Bit Mask.
//
// Since we ensure all the numbers in the window are coprime,
// we can safely use bitmask instead of counting.
//
// To remove number x from the window w, we apply w &= ~x.
// Since x is in w, x ⊆ w, so w &= ~x is equivalent to w ^= x.
class Solution4 {
  using Prime = uint8_t;  // contains primes 2, 3, 5, 7

  static constexpr Prime primes[] = {
      0,       //
      0b0000,  //
      0b0001,  //
      0b0010,  //
      0b0001,  //
      0b0100,  //
      0b0011,  //
      0b1000,  //
      0b0001,  //
      0b0010,  //
      0b0101,  //
  };

 public:
  int maxLength(const vector<int>& nums) {
    const int n = nums.size();

    int maxLen = 2;

    // window [i, j]
    int i = 0;
    Prime window = {};
    for (int j = 0; j < n; ++j) {
      const Prime num = primes[nums[j]];

      // Contains common prime i.e. not coprime => shrink the window
      while (window & num) window ^= primes[nums[i++]];

      // Update
      window |= num;
      maxLen = max(maxLen, j - i + 1);
    }

    return maxLen;
  }
};
