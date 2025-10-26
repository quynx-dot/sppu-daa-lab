#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip> 
using namespace std;

// 1. Fractional Knapsack (Greedy Approach) 

struct Item {
    int value;
    int weight;
    double ratio; // Value per unit of weight

    Item(int v, int w) : value(v), weight(w) {
        ratio = (double)value / weight;
    }
};

bool compareItems(const Item& a, const Item& b) {
    return a.ratio > b.ratio;
}


double fractional_knapsack(int W, vector<Item>& items) {
    // Sort items by value-to-weight ratio in descending order
    sort(items.begin(), items.end(), compareItems);
    
    double total_value = 0.0;
    int current_weight = 0;
    
    cout << "\n--- Solving Fractional Knapsack (Greedy) ---" << endl;
    
    for (const auto& item : items) {
        if (current_weight + item.weight <= W) {
            // Take the whole item
            current_weight += item.weight;
            total_value += item.value;
            cout << "Took entire item: value=" << item.value 
                 << ", weight=" << item.weight << ", ratio=" << fixed << setprecision(2) << item.ratio << endl;
        } else {
            // Take a fraction of the item
            int remaining_weight = W - current_weight;
            double fraction = (double)remaining_weight / item.weight;
            total_value += item.value * fraction;
            current_weight += remaining_weight;
            cout << "Took " << fixed << setprecision(2) << (fraction * 100) 
                 << "% of item: value=" << (item.value * fraction) 
                 << ", weight=" << remaining_weight << ", ratio=" << item.ratio << endl;
            break; // Knapsack is full
        }
    }
    return total_value;
}

// 2. 0/1 Knapsack (Dynamic Programming Approach) 

int knapsack_01_dp(int W, const vector<int>& weights, const vector<int>& values, int n) {
    // Create a DP table: dp[i][w] will store the max value using
    // the first 'i' items with a capacity of 'w'.
    vector<vector<int>> dp(n + 1, vector<int>(W + 1, 0));
    
    // Build table dp[][] in bottom-up manner
    for (int i = 0; i <= n; ++i) {
        for (int w = 0; w <= W; ++w) {
            if (i == 0 || w == 0) {
                // Base case: no items or no capacity
                dp[i][w] = 0;
            } else if (weights[i - 1] <= w) {
                // Two choices:
                // 1. Include the (i-1)th item
                // 2. Don't include the (i-1)th item
                dp[i][w] = max(
                    values[i - 1] + dp[i - 1][w - weights[i - 1]], // Include
                    dp[i - 1][w]                                   // Exclude
                );
            } else {
                // Can't include the (i-1)th item as it's too heavy
                dp[i][w] = dp[i - 1][w];
            }
        }
    }
    return dp[n][W];
}

// 3. Demonstration: Greedy Fails for 0/1 Knapsack 
int knapsack_01_greedy(int W, vector<Item>& items) {
    sort(items.begin(), items.end(), compareItems);
    
    int total_value = 0;
    int current_weight = 0;
    
    cout << "\n--- Solving 0/1 Knapsack (Greedy by Ratio - DEMO) ---" << endl;
    
    for (const auto& item : items) {
        if (current_weight + item.weight <= W) {
            // Take the whole item (since it's 0/1, no fractions)
            current_weight += item.weight;
            total_value += item.value;
            cout << "Took entire item: value=" << item.value 
                 << ", weight=" << item.weight << ", ratio=" << fixed << setprecision(2) << item.ratio << endl;
        }
        // Cannot take a fraction, so we just skip
    }
    return total_value;
}

// --- Main Execution ---

int main() {
    // A specific example to show the difference
    int W_demo = 50;
    
    // Items for the demo
    vector<Item> items_demo = {
        Item(60, 10),  // Ratio: 6.0
        Item(100, 20), // Ratio: 5.0
        Item(120, 30)  // Ratio: 4.0
    };
    
    vector<int> values_demo;
    vector<int> weights_demo;
    for(const auto& item : items_demo) {
        values_demo.push_back(item.value);
        weights_demo.push_back(item.weight);
    }
    int n_demo = values_demo.size();

    cout << "--- Problem Instance ---" << endl;
    cout << "Knapsack Capacity: " << W_demo << endl;
    cout << "Items (Value, Weight, Ratio):" << endl;
    for (const auto& i : items_demo) {
        cout << "  - (" << i.value << ", " << i.weight << ", " << fixed << setprecision(2) << i.ratio << ")" << endl;
    }
    
    // 1. Solve as Fractional Knapsack (Greedy is Optimal)
    vector<Item> items_frac = items_demo; // Create a copy for fractional
    double max_frac_val = fractional_knapsack(W_demo, items_frac);
    cout << "\nMax Value (Fractional Knapsack): " << max_frac_val << endl;
    cout << string(30, '=') << endl;
    
    // 2. Solve as 0/1 Knapsack (Applying Greedy Strategy)
    vector<Item> items_01_greedy = items_demo; // Create a copy for greedy 0/1
    int greedy_01_val = knapsack_01_greedy(W_demo, items_01_greedy);
    cout << "\nTotal Value (0/1 Knapsack using Greedy): " << greedy_01_val << endl;
    cout << "Greedy picks items with weight 10 and 20 (values 60, 100) for a total of 160." << endl;
    cout << string(30, '=') << endl;

    // 3. Solve as 0/1 Knapsack (Applying DP Strategy)
    cout << "\n--- Solving 0/1 Knapsack (Dynamic Programming) ---" << endl;
    int optimal_01_val = knapsack_01_dp(W_demo, weights_demo, values_demo, n_demo);
    cout << "\nMax Value (0/1 Knapsack using DP): " << optimal_01_val << endl;
    cout << "DP finds the optimal solution by picking items with weight 20 and 30 (values 100, 120) for a total of 220." << endl;
    cout << string(30, '=') << endl;
    
    // 4. Conclusion
    cout << "\n--- Conclusion ---" << endl;
    cout << "Greedy Strategy (for 0/1): " << greedy_01_val << endl;
    cout << "DP Strategy (for 0/1):     " << optimal_01_val << endl;
    cout << "\nAs shown, the Greedy strategy (choosing by best ratio) is sub-optimal for the 0/1 Knapsack problem." << endl;
    cout << "Dynamic Programming considers all possibilities and finds the true optimal solution." << endl;
    
    return 0;
}
