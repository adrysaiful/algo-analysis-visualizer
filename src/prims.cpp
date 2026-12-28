// ============================================================================
// Algorithm 1 (Greedy): Prim's Algorithm for Minimum Spanning Tree (MST)
// Language: C++17 (Standard Portable C++)
// ============================================================================
#include <iostream>
#include <vector>
#include <queue>
#include <tuple>
#include <iomanip>
#include <string>

using namespace std;

// Edge entry stored in the min-heap: (weight, parentVertex, targetVertex)
using HeapEntry = tuple<int, int, int>;

struct MSTEdge {
    int u;
    int v;
    int weight;
};

struct PrimResult {
    vector<MSTEdge> mstEdges;
    int totalWeight = 0;
    long long heapOperations = 0;
    long long edgeChecks = 0;
};

PrimResult primMST(int V, const vector<vector<pair<int, int>>>& adj,
                   const vector<string>& labels, int startVertex = 0, bool verbose = true) {
    PrimResult result;
    vector<bool> inMST(V, false);

    // Min-heap ordered by smallest edge weight
    priority_queue<HeapEntry, vector<HeapEntry>, greater<HeapEntry>> minHeap;

    // Start from startVertex with weight 0 and parent -1
    minHeap.push({0, -1, startVertex});
    result.heapOperations++;

    if (verbose) {
        cout << "Step-by-step execution (starting at vertex " << labels[startVertex] << "):\n";
        cout << left << setw(8) << "Step" << setw(18) << "Selected Edge"
             << setw(10) << "Weight" << "Running Total\n";
        cout << string(50, '-') << "\n";
    }

    int step = 0;
    while (!minHeap.empty() && static_cast<int>(result.mstEdges.size()) < V - 1) {
        auto [weight, parent, u] = minHeap.top();
        minHeap.pop();
        result.heapOperations++;

        // Skip if vertex u is already included in the MST
        if (inMST[u]) {
            continue;
        }

        // Greedy choice: include the minimum-weight crossing edge
        inMST[u] = true;
        if (parent != -1) {
            result.mstEdges.push_back({parent, u, weight});
            result.totalWeight += weight;
            step++;
            if (verbose) {
                cout << left << setw(8) << step
                     << setw(18) << (labels[parent] + " -- " + labels[u])
                     << setw(10) << weight
                     << result.totalWeight << "\n";
            }
        }

        // Push all edges from newly added vertex u to unvisited neighbors
        for (const auto& [v, w] : adj[u]) {
            result.edgeChecks++;
            if (!inMST[v]) {
                minHeap.push({w, u, v});
                result.heapOperations++;
            }
        }
    }

    return result;
}

void addUndirectedEdge(vector<vector<pair<int, int>>>& adj, int u, int v, int w) {
    adj[u].push_back({v, w});
    adj[v].push_back({u, w});
}

void printResultSummary(const PrimResult& res, const vector<string>& labels) {
    cout << "\nFinal Minimum Spanning Tree (Prim's):\n";
    for (const auto& e : res.mstEdges) {
        cout << "  " << labels[e.u] << " -- " << labels[e.v] << "  (weight = " << e.weight << ")\n";
    }
    cout << "Total MST Weight       : " << res.totalWeight << "\n";
    cout << "Edges Selected         : " << res.mstEdges.size() << "\n";
    cout << "Min-Heap Operations    : " << res.heapOperations << "\n";
    cout << "Adjacency Edge Checks  : " << res.edgeChecks << "\n";
}

int main() {
    cout << "============================================================\n";
    cout << "  PRIM'S ALGORITHM - MINIMUM SPANNING TREE (GREEDY)         \n";
    cout << "============================================================\n\n";

    // ------------------------------------------------------------------------
    // Test Case 1: 5-Vertex Graph (Matches Hand Trace & Kruskal's Test Case 1)
    // ------------------------------------------------------------------------
    cout << "[Test Case 1] 5-Vertex Weighted Graph (A-E, 7 Edges)\n";
    cout << "------------------------------------------------------------\n";
    int V1 = 5;
    vector<string> labels1 = {"A", "B", "C", "D", "E"};
    vector<vector<pair<int, int>>> adj1(V1);
    addUndirectedEdge(adj1, 0, 1, 2); // A-B (2)
    addUndirectedEdge(adj1, 0, 3, 6); // A-D (6)
    addUndirectedEdge(adj1, 1, 2, 3); // B-C (3)
    addUndirectedEdge(adj1, 1, 3, 8); // B-D (8)
    addUndirectedEdge(adj1, 1, 4, 5); // B-E (5)
    addUndirectedEdge(adj1, 2, 4, 7); // C-E (7)
    addUndirectedEdge(adj1, 3, 4, 9); // D-E (9)

    PrimResult res1 = primMST(V1, adj1, labels1, 0, true);
    printResultSummary(res1, labels1);

    // ------------------------------------------------------------------------
    // Test Case 2: 6-Vertex Campus Fiber-Optic Network (9 Edges)
    // ------------------------------------------------------------------------
    cout << "\n[Test Case 2] 6-Vertex Campus Fiber Network (N0-N5, 9 Edges)\n";
    cout << "------------------------------------------------------------\n";
    int V2 = 6;
    vector<string> labels2 = {"N0", "N1", "N2", "N3", "N4", "N5"};
    vector<vector<pair<int, int>>> adj2(V2);
    addUndirectedEdge(adj2, 0, 1, 4);
    addUndirectedEdge(adj2, 0, 2, 4);
    addUndirectedEdge(adj2, 1, 2, 2);
    addUndirectedEdge(adj2, 2, 3, 3);
    addUndirectedEdge(adj2, 2, 5, 2);
    addUndirectedEdge(adj2, 2, 4, 4);
    addUndirectedEdge(adj2, 3, 4, 3);
    addUndirectedEdge(adj2, 4, 5, 3);
    addUndirectedEdge(adj2, 1, 3, 6);

    PrimResult res2 = primMST(V2, adj2, labels2, 0, true);
    printResultSummary(res2, labels2);

    return 0;
}
