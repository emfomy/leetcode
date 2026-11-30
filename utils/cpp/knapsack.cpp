#include <algorithm>
#include <vector>

using namespace std;

class Knapsack {
  using Item = pair<int, int>;         // price, value
  using Item3 = tuple<int, int, int>;  // price, value, count

  // Loop for item first, then loop for money from largest to smallest
  int solve01(const vector<Item>& items, int budget) {
    auto dp = vector<int>(budget + 1);

    for (const auto [price, value] : items) {
      for (int i = budget; i >= price; --i) {
        dp[i] = max(dp[i], dp[i - price] + value);
      }
    }

    return dp.back();
  }

  // Loop for item first, then loop for money from smallest to largest
  int solveUnbounded(const vector<Item>& items, int budget) {
    auto dp = vector<int>(budget + 1);

    for (const auto [price, value] : items) {
      for (int i = price; i <= budget; ++i) {
        dp[i] = max(dp[i], dp[i - price] + value);
      }
    }

    return dp.back();
  }

  // Binary splitting: split count into 1, 2, 4, ..., remainder,
  // and treat each chunk as a 0/1 item.
  int solveBounded(const vector<Item3>& items3, int budget) {
    auto dp = vector<int>(budget + 1);

    for (auto [price, value, count] : items3) {
      for (int b = 1; count > 0; b <<= 1) {  // chuck size 2^b (or remainder)
        int take = min(b, count);
        count -= take;

        int price_ = price * take;
        int value_ = value * take;
        for (int i = budget; i >= price_; --i) {
          dp[i] = max(dp[i], dp[i - price_] + value_);
        }
      }
    }

    return dp.back();
  }
};
