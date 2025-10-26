import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

// Represents a directed edge in the graph
class Edge {
    int src, dest, weight;

    public Edge(int src, int dest, int weight) {
        this.src = src;
        this.dest = dest;
        this.weight = weight;
    }
}

// Graph class
class Graph {
    private int V; // Vertices
    private int E; // Edges
    private List<Edge> edges; 

    public Graph(int vertices) {
        this.V = vertices;
        this.E = 0;
        this.edges = new ArrayList<>();
    }

    public void addEdge(int u, int v, int w) {
        this.edges.add(new Edge(u, v, w));
        this.E++;
    }

    private void printDistances(int[] dist) {
        System.out.println("\nVertex \tDistance from Source");
        for (int i = 0; i < V; ++i) {
            if (dist[i] == Integer.MAX_VALUE) {
                System.out.println(i + "\tINF");
            } else {
                System.out.println(i + "\t" + dist[i]);
            }
        }
    }

    private void printTimeComplexity(long durationNanos) {
        System.out.println("\n--- Time Complexity Verification ---");
        System.out.println("V = " + V + ", E = " + E);
        System.out.println("Theoretical complexity: O(V * E) = O(" + (V * E) + ")");
        double durationSeconds = durationNanos / 1_000_000_000.0;
        System.out.printf("Actual execution time: %.8f seconds%n", durationSeconds);
        System.out.println("Total time complexity is O(V*E).");
    }

    public void bellmanFord(int src) {
        long startTime = System.nanoTime();

        // Step 1: Initialize distances
        int[] dist = new int[V];
        Arrays.fill(dist, Integer.MAX_VALUE);
        dist[src] = 0;

        // Step 2: Relax all edges |V| - 1 times
        for (int i = 1; i <= V - 1; ++i) {
            for (Edge edge : edges) {
                int u = edge.src;
                int v = edge.dest;
                int w = edge.weight;
                if (dist[u] != Integer.MAX_VALUE && dist[u] + w < dist[v]) {
                    dist[v] = dist[u] + w;
                }
            }
        }

        // Step 3: Check for negative-weight cycles
        for (Edge edge : edges) {
            int u = edge.src;
            int v = edge.dest;
            int w = edge.weight;
            if (dist[u] != Integer.MAX_VALUE && dist[u] + w < dist[v]) {
                System.out.println("Graph contains a negative weight cycle!");
                long endTime = System.nanoTime();
                printTimeComplexity(endTime - startTime);
                return;
            }
        }

        long endTime = System.nanoTime();

        System.out.println("No negative weight cycle found.");
        printDistances(dist);
        printTimeComplexity(endTime - startTime);
    }
}

public class BellmanFord {
    public static void main(String[] args) {
        int V = 5;
        Graph g = new Graph(V);
        g.addEdge(0, 1, -1);
        g.addEdge(0, 2, 4);
        g.addEdge(1, 2, 3);
        g.addEdge(1, 3, 2);
        g.addEdge(1, 4, 2);
        g.addEdge(3, 2, 5);
        g.addEdge(3, 1, 1);
        g.addEdge(4, 3, -3);

        System.out.println("--- Running Bellman-Ford (Source = 0) ---");
        g.bellmanFord(0);

        System.out.println("\n" + "========================================" + "\n");

        // Example with a negative cycle
        int V_cycle = 4;
        Graph gCycle = new Graph(V_cycle);
        gCycle.addEdge(0, 1, 1);
        gCycle.addEdge(1, 2, -1);
        gCycle.addEdge(2, 3, -1);
        gCycle.addEdge(3, 1, -1); 

        System.out.println("--- Running Bellman-Ford on new graph (Source = 0) ---");
        gCycle.bellmanFord(0);
    }
}
