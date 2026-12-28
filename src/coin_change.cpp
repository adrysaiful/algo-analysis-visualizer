// ============================================================================
// Algorithm 3 (Dynamic Programming): Making Money Change / Coin Denomination
// Language: C++17 (Standard Portable C++)
// ============================================================================
#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <limits>

using namespace std;

struct CoinChangeResult {
    int minCoins = -1;
    vector<int> chosenCoins;
    vector<int> dpTable;
    long long basicOperations = 0;
};

// Bottom-Up Dynamic Programming for Minimum Coin Change
CoinChangeResult coinChangeDP(const vector<int>& coins, int amount) {
    const int INF = numeric_limits<int>::max() / 2;
    CoinChangeResult res;
    res.dpTable.assign(amount + 1, INF);
    vector<int> parentCoin(amount + 1, -1);

    // Base case: 0 coins needed to make amount 0
    res.dpTable[0] = 0;

    // Fill DP table from sub-amount 1 up to target amount
    for (int i = 1; i <= amount; ++i) {
        for (int coin : coins) {
            res.basicOperations++; // Basic operation: check coin & compare
            if (coin <= i && res.dpTable[i - coin] + 1 < res.dpTable[i]) {
                res.dpTable[i] = res.dpTable[i - coin] + 1;
                parentCoin[i] = coin;
            }
        }
    }

    if (res.dpTable[amount] >= INF) {
        res.minCoins = -1;
        return res;
    }

    res.minCoins = res.dpTable[amount];

    // Backtrack to reconstruct the optimal coin combination
    int curr = amount;
    while (curr > 0) {
        int c = parentCoin[curr];
        res.chosenCoins.push_back(c);
        curr -= c;
    }
    sort(res.chosenCoins.rbegin(), res.chosenCoins.rend());
    return res;
}

// Greedy approach for comparison (picks largest possible coin repeatedly)
vector<int> coinChangeGreedy(vector<int> coins, int amount) {
    sort(coins.rbegin(), coins.rend());
    vector<int> used;
    int rem = amount;
    for (int c : coins) {
        while (rem >= c) {
            used.push_back(c);
            rem -= c;
        }
    }
    if (rem != 0) return {}; // Greedy failed to form exact amount
    return used;
}

void runTestCase(const string& title, const vector<int>& coins, int amount) {
    cout << title << "\n";
    cout << "------------------------------------------------------------\n";
    cout << "Coin Denominations : { ";
    for (size_t i = 0; i < coins.size(); ++i) {
        cout << coins[i] << (i + 1 < coins.size() ? ", " : " ");
    }
    cout << "}\nTarget Amount      : " << amount << "\n\n";

    CoinChangeResult res = coinChangeDP(coins, amount);

    // Print DP Table
    cout << "DP Table (Amount -> Min Coins):\n  Amt : ";
    for (int i = 0; i <= amount; ++i) cout << setw(4) << i;
    cout << "\n  dp[]: ";
    for (int i = 0; i <= amount; ++i) {
        if (res.dpTable[i] >= numeric_limits<int>::max() / 4)
            cout << setw(4) << "INF";
        else
            cout << setw(4) << res.dpTable[i];
    }
    cout << "\n\n";

    if (res.minCoins == -1) {
        cout << "DP Result          : IMPOSSIBLE (cannot form exact amount)\n";
    } else {
        cout << "DP Min Coins       : " << res.minCoins << "  ->  Coins used: { ";
        for (size_t i = 0; i < res.chosenCoins.size(); ++i) {
            cout << res.chosenCoins[i] << (i + 1 < res.chosenCoins.size() ? ", " : " ");
        }
        cout << "}\n";
    }

    // Compare with Greedy
    vector<int> greedyCoins = coinChangeGreedy(coins, amount);
    if (greedyCoins.empty()) {
        cout << "Greedy Comparison  : FAILED to make exact change\n";
    } else {
        cout << "Greedy Comparison  : " << greedyCoins.size() << " coins  ->  { ";
        for (size_t i = 0; i < greedyCoins.size(); ++i) {
            cout << greedyCoins[i] << (i + 1 < greedyCoins.size() ? ", " : " ");
        }
        cout << "}";
        if (res.minCoins != -1 && static_cast<int>(greedyCoins.size()) > res.minCoins) {
            cout << "  [SUBOPTIMAL!]";
        }
        cout << "\n";
    }

    cout << "Basic Operations   : " << res.basicOperations
         << "  (amount * numCoins = " << amount << " * " << coins.size() << ")\n\n";
}

int main() {
    cout << "============================================================\n";
    cout << "  MAKING MONEY CHANGE - DYNAMIC PROGRAMMING                 \n";
    cout << "============================================================\n\n";

    // Test Case 1: Classic Counterexample to Greedy (Matches Hand Trace)
    runTestCase("[Test Case 1] Non-Canonical Coins {1, 3, 4}, Amount = 6", {1, 3, 4}, 6);

    // Test Case 2: Larger Non-Canonical System
    runTestCase("[Test Case 2] Coins {1, 4, 5, 10}, Amount = 13", {1, 4, 5, 10}, 13);

    // Test Case 3: Unreachable Amount Edge Case
    runTestCase("[Test Case 3] Impossible Amount Edge Case {2, 5}, Amount = 3", {2, 5}, 3);

    return 0;
}
