import java.util.ArrayList;
import java.util.List;
import java.util.Locale;

/**
 * Class for items with weight and value.
 */
class Item {
    int value;
    int weight;
    double ratio; // Value per unit of weight

    public Item(int value, int weight) {
        this.value = value;
        this.weight = weight;
        this.ratio = (double) value / weight;
    }
}

public class KnapsackComparison {

    /**
     * Solves the Fractional Knapsack problem using a greedy strategy.
     */
    public static double fractionalKnapsack(int W, List<Item> items) {
        items.sort((a, b) -> Double.compare(b.ratio, a.ratio));

        double totalValue = 0.0;
        int currentWeight = 0;

        System.out.println("\n--- Solving Fractional Knapsack (Greedy) ---");

        for (Item item : items) {
            if (currentWeight + item.weight <= W) {
                // Take the whole item
                currentWeight += item.weight;
                totalValue += item.value;
            } else {
                // Take a fraction of the item
                int remainingWeight = W - currentWeight;
                double fraction = (double) remainingWeight / item.weight;
                totalValue += item.value * fraction;
                break; // Knapsack is full
            }
        }
        return totalValue;
    }

    /**
     * Solves the 0/1 Knapsack problem using Dynamic Programming.
     */
    public static int knapsack01DP(int W, int[] weights, int[] values, int n) {
        // dp[i][w] = max value using first 'i' items with capacity 'w'
        int[][] dp = new int[n + 1][W + 1];

        for (int i = 0; i <= n; i++) {
            for (int w = 0; w <= W; w++) {
                if (i == 0 || w == 0) {
                    dp[i][w] = 0;
                } else if (weights[i - 1] <= w) {
                    // max(include item, exclude item)
                    dp[i][w] = Math.max(
                            values[i - 1] + dp[i - 1][w - weights[i - 1]], 
                            dp[i - 1][w]                                   
                    );
                } else {
                    // Can't include item
                    dp[i][w] = dp[i - 1][w];
                }
            }
        }
        return dp[n][W];
    }

    /**
     * Applies the greedy strategy (by ratio) to the 0/1 problem.
     * NON-OPTIMAL demo.
     */
    public static int knapsack01Greedy(int W, List<Item> items) {
        items.sort((a, b) -> Double.compare(b.ratio, a.ratio));

        int totalValue = 0;
        int currentWeight = 0;

        System.out.println("\n--- Solving 0/1 Knapsack (Greedy by Ratio - DEMO) ---");

        for (Item item : items) {
            if (currentWeight + item.weight <= W) {
                // Take the whole item (no fractions)
                currentWeight += item.weight;
                totalValue += item.value;
            }
        }
        return totalValue;
    }

    public static void main(String[] args) {
        int W_demo = 50;

        List<Item> itemsDemo = new ArrayList<>();
        itemsDemo.add(new Item(60, 10));  // Ratio: 6.0
        itemsDemo.add(new Item(100, 20)); // Ratio: 5.0
        itemsDemo.add(new Item(120, 30)); // Ratio: 4.0

        int[] valuesDemo = itemsDemo.stream().mapToInt(i -> i.value).toArray();
        int[] weightsDemo = itemsDemo.stream().mapToInt(i -> i.weight).toArray();
        int nDemo = valuesDemo.length;

        System.out.println("--- Problem Instance ---");
        System.out.println("Knapsack Capacity: " + W_demo);
        System.out.println("Items (Value, Weight, Ratio):");
        for (Item i : itemsDemo) {
            System.out.printf(Locale.US, "  - (%d, %d, %.2f)%n", i.value, i.weight, i.ratio);
        }

        // 1. Fractional Knapsack
        List<Item> itemsFrac = new ArrayList<>(itemsDemo);
        double maxFracVal = fractionalKnapsack(W_demo, itemsFrac);
        System.out.println("\nMax Value (Fractional Knapsack): " + maxFracVal);
        System.out.println("==============================");

        // 2. 0/1 Knapsack (Greedy)
        List<Item> items01Greedy = new ArrayList<>(itemsDemo);
        int greedy01Val = knapsack01Greedy(W_demo, items01Greedy);
        System.out.println("\nTotal Value (0/1 Knapsack using Greedy): " + greedy01Val);
        System.out.println("==============================");

        // 3. 0/1 Knapsack (DP)
        System.out.println("\n--- Solving 0/1 Knapsack (Dynamic Programming) ---");
        int optimal01Val = knapsack01DP(W_demo, weightsDemo, valuesDemo, nDemo);
        System.out.println("\nMax Value (0/1 Knapsack using DP): " + optimal01Val);
        System.out.println("==============================");

        // 4. Conclusion
        System.out.println("\n--- Conclusion ---");
        System.out.println("Greedy Strategy (for 0/1): " + greedy01Val);
        System.out.println("DP Strategy (for 0/1):     " + optimal01Val);
        System.out.println("\nGreedy strategy is sub-optimal for 0/1 Knapsack.");
    }
}
