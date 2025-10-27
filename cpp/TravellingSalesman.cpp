#include <iostream>
#include <vector>
#include <queue>     // For priority_queue
#include <climits>   // For INT_MAX
#include <algorithm> // For copy

using namespace std;

// --- Using global variables is easier to cram ---
#define N 4 // Number of cities
int adj[N][N]; // Adjacency matrix
vector<int> final_path;
int final_cost = INT_MAX;

/**
 * Node for the priority queue
 * path: path taken so far
 * cost: actual cost of the path
 * bound: estimated (lower bound) cost
 * level: number of cities visited
 * visited: boolean array
 */
struct Node {
    vector<int> path;
    int cost;
    int bound;
    int level;
    bool visited[N];

    // For the min-priority queue
    bool operator>(const Node& other) const {
        return bound > other.bound;
    }
};

/**
 * Calculates the lower bound for a node.
 * This is the hardest part to memorize!
 * Logic: cost + (min edge from last city) + (sum of min edges from all unvisited)
 */
int calculate_bound(const Node& node) {
    int bound = node.cost;
    int last_city = node.path.back();

    // 1. Add min edge from last_city to an unvisited city
    int min_edge_out = INT_MAX;
    for (int i = 0; i < N; ++i) {
        if (!node.visited[i] && adj[last_city][i] != INT_MAX) {
            min_edge_out = min(min_edge_out, adj[last_city][i]);
        }
    }
    // If no unvisited city, use edge back to start
    if (min_edge_out == INT_MAX) {
        min_edge_out = (adj[last_city][0] == INT_MAX) ? 0 : adj[last_city][0];
    }
    bound += min_edge_out;

    // 2. Add min edges from all unvisited cities
    for (int i = 0; i < N; ++i) {
        if (!node.visited[i]) {
            int min_edge_in = INT_MAX;
            for (int j = 0; j < N; ++j) {
                // To any other node (incl. start)
                if (i != j && adj[i][j] != INT_MAX) {
                    min_edge_in = min(min_edge_in, adj[i][j]);
                }
            }
            bound += (min_edge_in == INT_MAX) ? 0 : min_edge_in;
        }
    }
    return bound;
}

/**
 * The main TSP solver (LC Branch and Bound)
 */
void tsp() {
    priority_queue<Node, vector<Node>, greater<Node>> pq;

    // --- Create the root node ---
    Node root;
    root.level = 0;
    root.cost = 0;
    root.path.push_back(0); // Start at city 0
    fill_n(root.visited, N, false);
    root.visited[0] = true;
    root.bound = calculate_bound(root);

    pq.push(root);

    // --- Main B&B Loop ---
    while (!pq.empty()) {
        Node curr = pq.top();
        pq.pop();

        // 1. PRUNE: If this path already looks worse, skip it
        if (curr.bound > final_cost) {
            continue;
        }

        // 2. CHECK FOR SOLUTION: Have we visited all cities?
        if (curr.level == N - 1) {
            // It's a full path. Check if it's a valid tour.
            if (adj[curr.path.back()][0] != INT_MAX) {
                int total_cost = curr.cost + adj[curr.path.back()][0];
                
                // Is this a new best solution?
                if (total_cost < final_cost) {
                    final_cost = total_cost;
                    final_path = curr.path;
                    final_path.push_back(0); // Add start to end
                }
            }
            continue; // Node is done
        }

        // 3. BRANCH: Explore all unvisited children
        for (int next_city = 0; next_city < N; ++next_city) {
            if (!curr.visited[next_city] && adj[curr.path.back()][next_city] != INT_MAX) {
                
                Node child = curr; // Start by copying parent
                child.level++;
                child.path.push_back(next_city);
                child.visited[next_city] = true;
                child.cost += adj[curr.path.back()][next_city];

                // Re-calculate bound for the child
                child.bound = calculate_bound(child);

                // PRUNE: Only add child if it's *still* promising
                if (child.bound < final_cost) {
                    pq.push(child);
                }
            }
        }
    }
}

int main() {
    // City matrix: N=4
    int temp_adj[N][N] = {
        {INT_MAX, 10, 15, 20},
        {10, INT_MAX, 35, 25},
        {15, 35, INT_MAX, 30},
        {20, 25, 30, INT_MAX}
    };
    
    // Copy to global matrix
    for(int i=0; i<N; ++i) {
        for(int j=0; j<N; ++j) {
            adj[i][j] = temp_adj[i][j];
        }
    }

    cout << "--- Solving TSP (LC Branch and Bound) ---" << endl;

    tsp(); // Run the solver

    cout << "Minimum Cost: " << final_cost << endl;
    cout << "Path: ";
    for (int city : final_path) {
        cout << city << " -> ";
    }
    cout << "\b\b\b  " << endl; // Clean up arrow

    return 0;
}
