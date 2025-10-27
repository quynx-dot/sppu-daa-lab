#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip> 

using namespace std;

struct Item {
    int v; // value
    int w; // weight
    double r; // ratio

    Item(int val, int wt) : v(val), w(wt) {
        r = (double)v / w;
    }
};

bool compare(const Item& a, const Item& b) {
    return a.r > b.r; // Sort by highest ratio
}

/**
 * Greedy strategy for Fractional Knapsack
 */
double greedy_frac(int W, vector<Item>& items) {
    sort(items.begin(), items.end(), compare);
    
    double total_val = 0.0;
    int current_wt = 0;
    
    cout << "\n--- Solving Fractional Knapsack ---" << endl;
    
    for (const auto& item : items) {
        if (current_wt + item.w <= W) {
            // Take all
            current_wt += item.w;
            total_val += item.v;
        } else {
            // Take fraction
            int rem_wt = W - current_wt;
            double frac = (double)rem_wt / item.w;
            total_val += item.v * frac;
            break; 
        }
    }
    return total_val;
}

/**
 * Dynamic Programming for 0/1 Knapsack
 */
int dp_01(int W, const vector<int>& wts, const vector<int>& vals, int n) {
    // dp[i][w] = max value
    vector<vector<int>> dp(n + 1, vector<int>(W + 1, 0));
    
    for (int i = 1; i <= n; ++i) {
        for (int w = 1; w <= W; ++w) {
            
            // Item w[i-1], v[i-1]
            if (wts[i - 1] <= w) {
                // Choice: max(include, exclude)
                dp[i][w] = max(
                    vals[i - 1] + dp[i - 1][w - wts[i - 1]], // Include
                    dp[i - 1][w]                            // Exclude
                );
            } else {
                // Can't include, must exclude
                dp[i][w] = dp[i - 1][w];
            }
        }
    }
    return dp[n][W];
}

/**
 * Greedy strategy (fail demo) for 0/1 Knapsack
 */
int greedy_01_fail(int W, vector<Item>& items) {
    sort(items.begin(), items.end(), compare);
    
    int total_val = 0;
    int current_wt = 0;
    
    cout << "\n--- Solving 0/1 Knapsack (Greedy Fail Demo) ---" << endl;
    
    for (const auto& item : items) {
        if (current_wt + item.w <= W) {
            // Take all (no fractions)
            current_wt += item.w;
            total_val += item.v;
        }
    }
    return total_val;
}

int main() {
    int W = 50;
    
    vector<Item> items = {
        Item(60, 10),  // r: 6.0
        Item(100, 20), // r: 5.0
        Item(120, 30)  // r: 4.0
    };
    
    vector<int> vals = {60, 100, 120};
    vector<int> wts = {10, 20, 30};
    int n = 3;

    cout << "Knapsack Capacity: " << W << endl;
    
    // 1. Fractional
    vector<Item> items_f = items; 
    double frac_val = greedy_frac(W, items_f);
    cout << "Fractional Value (Optimal): " << frac_val << endl;
    
    // 2. 0/1 Greedy (Fails)
    vector<Item> items_g = items; 
    int greedy_val = greedy_01_fail(W, items_g);
    cout << "0/1 Greedy Value (Sub-optimal): " << greedy_val << endl;

    // 3. 0/1 DP (Optimal)
    int dp_val = dp_01(W, wts, vals, n);
    cout << "0/1 DP Value (Optimal):     " << dp_val << endl;
    
    return 0;
}
