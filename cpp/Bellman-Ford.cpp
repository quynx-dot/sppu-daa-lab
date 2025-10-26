#include <iostream>
#include <vector>
#include <climits> // For INT_MAX
#include <chrono>  // For timing
#include <iomanip> 

using namespace std;
using namespace std::chrono;

// Represents a directed edge in the graph
struct Edge {
    int src, dest, weight;
};

class Graph {
private:
    int V; // Number of vertices
    int E; // Number of edges
    vector<Edge> edges; // List of all edges

public:
    Graph(int vertices) : V(vertices), E(0) {}

    void add_edge(int u, int v, int w) {
        edges.push_back({u, v, w});
        E++;
    }

    void print_distances(const vector<int>& dist) {
        cout << "\nVertex \tDistance from Source" << endl;
        for (int i = 0; i < V; ++i) {
            if (dist[i] == INT_MAX) {
                cout << i << "\tINF" << endl;
            } else {
                cout << i << "\t" << dist[i] << endl;
            }
        }
    }

    void print_time_complexity(duration<double> elapsed_seconds) {
        cout << "\n--- Time Complexity Verification ---" << endl;
        cout << "Graph properties: V = " << V << ", E = " << E << endl;
        cout << "Theoretical complexity: O(V * E)" << endl;
        cout << "O(" << V << " * " << E << ") = O(" << V * E << ") operations." << endl;
        
        cout << fixed << setprecision(8);
        cout << "\nActual execution time: " << elapsed_seconds.count() << " seconds" << endl;
        cout << "Analysis: The algorithm consists of two main parts:" << endl;
        cout << "1. Relaxation Loop: Runs (V-1) times. Inside, it loops over all E edges." << endl;
        cout << "   Complexity: O((V-1) * E) = O(V*E)" << endl;
        cout << "2. Cycle Check Loop: Runs 1 time. Inside, it loops over all E edges." << endl;
        cout << "   Complexity: O(E)" << endl;
        cout << "Total time complexity = O(V*E) + O(E) = O(V*E)" << endl;
    }

    void bellman_ford(int src) {
        
        auto start_time = high_resolution_clock::now();
      
        vector<int> dist(V, INT_MAX);
        dist[src] = 0;

        // Step 2: Relax all edges |V| - 1 times.
        // This is the DP part. After i iterations, 'dist[v]' holds
        // the shortest path from src to v using at most 'i' edges.
        for (int i = 1; i <= V - 1; ++i) {
            // Inner loop iterates over all E edges
            for (const auto& edge : edges) {
                int u = edge.src;
                int v = edge.dest;
                int w = edge.weight;
                if (dist[u] != INT_MAX && dist[u] + w < dist[v]) {
                    dist[v] = dist[u] + w;
                }
            }
        }

        // Step 3: Check for negative-weight cycles.
        // Run the relaxation one more time (the V-th time).
        for (const auto& edge : edges) {
            int u = edge.src;
            int v = edge.dest;
            int w = edge.weight;
            if (dist[u] != INT_MAX && dist[u] + w < dist[v]) {
                cout << "Graph contains a negative weight cycle!" << endl;
                auto end_time = high_resolution_clock::now();
                print_time_complexity(end_time - start_time);
                return;
            }
        }
        
        auto end_time = high_resolution_clock::now();
        
        // If no cycle, print results and complexity analysis
        cout << "No negative weight cycle found." << endl;
        print_distances(dist);
        print_time_complexity(end_time - start_time);
    }
};

// --- Main Execution ---
int main() {
    int V = 5;
    Graph g(V);
    g.add_edge(0, 1, -1);
    g.add_edge(0, 2, 4);
    g.add_edge(1, 2, 3);
    g.add_edge(1, 3, 2);
    g.add_edge(1, 4, 2);
    g.add_edge(3, 2, 5);
    g.add_edge(3, 1, 1);
    g.add_edge(4, 3, -3);

    cout << "--- Running Bellman-Ford (Source = 0) ---" << endl;
    g.bellman_ford(0);
    
    cout << "\n" << string(40, '=') << "\n" << endl;
    
    // Example with a negative cycle
    int V_cycle = 4;
    Graph g_cycle(V_cycle);
    g_cycle.add_edge(0, 1, 1);
    g_cycle.add_edge(1, 2, -1);
    g_cycle.add_edge(2, 3, -1);
    g_cycle.add_edge(3, 1, -1); // Creates a cycle 1 -> 2 -> 3 -> 1

    cout << "--- Running Bellman-Ford on new graph (Source = 0) ---" << endl;
    g_cycle.bellman_ford(0);
    
    return 0;
}
