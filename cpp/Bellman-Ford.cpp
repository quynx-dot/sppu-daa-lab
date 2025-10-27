#include <iostream>
#include <vector>
#include <climits> // For INT_MAX
#include <string>  

using namespace std;

// --- Using global variables is easier to cram ---

struct Edge {
    int src, dest, weight;
};

int V, E;
vector<Edge> edges;

void add_edge(int u, int v, int w) {
    edges.push_back({u, v, w});
    E++;
}

void print_dist(const vector<int>& dist) {
    cout << "\nVertex \tDistance" << endl;
    for (int i = 0; i < V; ++i) {
        if (dist[i] == INT_MAX) {
            cout << i << "\tINF" << endl;
        } else {
            cout << i << "\t" << dist[i] << endl;
        }
    }
}

/**
 * Bellman-Ford Algorithm
 */
void bellman(int src) {
    vector<int> dist(V, INT_MAX);
    dist[src] = 0;

    // 1. Relax all edges V-1 times
    for (int i = 1; i <= V - 1; ++i) {
        for (const auto& edge : edges) {
            if (dist[edge.src] != INT_MAX && dist[edge.src] + edge.weight < dist[edge.dest]) {
                dist[edge.dest] = dist[edge.src] + edge.weight;
            }
        }
    }

    // 2. Check for negative cycles
    for (const auto& edge : edges) {
        if (dist[edge.src] != INT_MAX && dist[edge.src] + edge.weight < dist[edge.dest]) {
            cout << "Graph has a negative weight cycle!" << endl;
            return;
        }
    }
    
    cout << "No negative cycle." << endl;
    print_dist(dist);
}

int main() {
    V = 5;
    E = 0;
    add_edge(0, 1, -1);
    add_edge(0, 2, 4);
    add_edge(1, 2, 3);
    add_edge(1, 3, 2);
    add_edge(1, 4, 2);
    add_edge(3, 2, 5);
    add_edge(3, 1, 1);
    add_edge(4, 3, -3);

    cout << "--- Running Bellman-Ford (Src=0) ---" << endl;
    bellman(0);
    
    cout << "\n" << string(30, '=') << "\n" << endl;
    
    // --- Graph 2 (with cycle) ---
    edges.clear(); // Reset global edges
    V = 4;
    E = 0;
    add_edge(0, 1, 1);
    add_edge(1, 2, -1);
    add_edge(2, 3, -1);
    add_edge(3, 1, -1); 

    cout << "--- Running on Graph 2 (Src=0) ---" << endl;
    bellman(0);
    
    return 0;
}
