// ============================================================================
// Algorithm 2 (Greedy): Kruskal's Algorithm for Minimum Spanning Tree (MST)
// Language: C++17 (Standard Portable C++)
// ============================================================================
#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <string>

using namespace std;

struct Edge {
    int u;
    int v;
    int weight;
};

// Disjoint Set Union (Union-Find) with Path Compression & Union by Rank
class DisjointSet {
private:
    vector<int> parent;
    vector<int> rankVec;

public:
    long long findCalls = 0;

    explicit DisjointSet(int n) : parent(n), rankVec(n, 0) {
        for (int i = 0; i < n; ++i) {
            parent[i] = i;
        }
    }

    int findSet(int x) {
        findCalls++;
        if (parent[x] != x) {
            parent[x] = findSet(parent[x]); // Path compression
        }
        return parent[x];
    }

    bool unionSets(int a, int b) {
        int rootA = findSet(a);
        int rootB = findSet(b);
        if (rootA == rootB) {
            return false; // Already connected -> adding edge forms a cycle
        }
        // Union by rank
        if (rankVec[rootA] < rankVec[rootB]) {
            parent[rootA] = rootB;
        } else if (rankVec[rootA] > rankVec[rootB]) {
            parent[rootB] = rootA;
        } else {
            parent[rootB] = rootA;
            rankVec[rootA]++;
        }
        return true;
    }
};

struct KruskalResult {
    vector<Edge> mstEdges;
    int totalWeight = 0;
    long long sortComparisons = 0;
    long long findOperations = 0;
};

KruskalResult kruskalMST(int V, vector<Edge> edges, const vector<string>& labels, bool verbose = true) {
    KruskalResult result;

    // Step 1: Sort all edges in non-decreasing order of weight
    sort(edges.begin(), edges.end(), [&](const Edge& a, const Edge& b) {
        result.sortComparisons++;
        if (a.weight != b.weight) return a.weight < b.weight;
        if (a.u != b.u) return a.u < b.u;
        return a.v < b.v;
    });

    DisjointSet dsu(V);

    if (verbose) {
        cout << "Step-by-step evaluation of sorted edges:\n";
        cout << left << setw(12) << "Edge" << setw(10) << "Weight"
             << setw(26) << "Decision" << "Running Total\n";
        cout << string(64, '-') << "\n";
    }

    // Step 2: Greedily pick the lightest edge that does not form a cycle
    for (const auto& e : edges) {
        if (static_cast<int>(result.mstEdges.size()) == V - 1) {
            break;
        }

        bool merged = dsu.unionSets(e.u, e.v);
        if (merged) {
            result.mstEdges.push_back(e);
            result.totalWeight += e.weight;
        }

        if (verbose) {
            string edgeStr = labels[e.u] + " -- " + labels[e.v];
            string decision = merged ? "ACCEPTED (No cycle)" : "REJECTED (Forms cycle)";
            cout << left << setw(12) << edgeStr
                 << setw(10) << e.weight
                 << setw(26) << decision
                 << result.totalWeight << "\n";
        }
    }

    result.findOperations = dsu.findCalls;
    return result;
}

void printResultSummary(const KruskalResult& res, const vector<string>& labels) {
    cout << "\nFinal Minimum Spanning Tree (Kruskal's):\n";
    for (const auto& e : res.mstEdges) {
        cout << "  " << labels[e.u] << " -- " << labels[e.v] << "  (weight = " << e.weight << ")\n";
    }
    cout << "Total MST Weight       : " << res.totalWeight << "\n";
    cout << "Edges Selected         : " << res.mstEdges.size() << "\n";
    cout << "Sort Comparisons       : " << res.sortComparisons << "\n";
    cout << "DSU Find Operations    : " << res.findOperations << "\n";
}

int main() {
    cout << "============================================================\n";
    cout << "  KRUSKAL'S ALGORITHM - MINIMUM SPANNING TREE (GREEDY)      \n";
    cout << "============================================================\n\n";

    // ------------------------------------------------------------------------
    // Test Case 1: Same 5-Vertex Graph as Prim's Algorithm (Matches Hand Trace)
    // ------------------------------------------------------------------------
    cout << "[Test Case 1] 5-Vertex Weighted Graph (A-E, 7 Edges)\n";
    cout << "------------------------------------------------------------\n";
    int V1 = 5;
    vector<string> labels1 = {"A", "B", "C", "D", "E"};
    vector<Edge> edges1 = {
        {0, 1, 2}, // A-B (2)
        {0, 3, 6}, // A-D (6)
        {1, 2, 3}, // B-C (3)
        {1, 3, 8}, // B-D (8)
        {1, 4, 5}, // B-E (5)
        {2, 4, 7}, // C-E (7)
        {3, 4, 9}  // D-E (9)
    };

    KruskalResult res1 = kruskalMST(V1, edges1, labels1, true);
    printResultSummary(res1, labels1);

    // ------------------------------------------------------------------------
    // Test Case 2: 6-Vertex Campus Fiber Network (Shows Cycle Rejections)
    // ------------------------------------------------------------------------
    cout << "\n[Test Case 2] 6-Vertex Campus Fiber Network (N0-N5, 9 Edges)\n";
    cout << "------------------------------------------------------------\n";
    int V2 = 6;
    vector<string> labels2 = {"N0", "N1", "N2", "N3", "N4", "N5"};
    vector<Edge> edges2 = {
        {0, 1, 4}, {0, 2, 4}, {1, 2, 2},
        {2, 3, 3}, {2, 5, 2}, {2, 4, 4},
        {3, 4, 3}, {4, 5, 3}, {1, 3, 6}
    };

    KruskalResult res2 = kruskalMST(V2, edges2, labels2, true);
    printResultSummary(res2, labels2);

    return 0;
}
