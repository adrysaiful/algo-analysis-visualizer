// ============================================================================
// Algorithm 4 (Dynamic Programming): Fibonacci Sequence (DP vs. Naive Recursion)
// Language: C++17 (Standard Portable C++)
// ============================================================================
#include <iostream>
#include <vector>
#include <iomanip>
#include <chrono>

using namespace std;

// Approach 1: Bottom-Up Dynamic Programming (Tabulation) - O(n) time, O(n) space
long long fibTabulation(int n, vector<long long>& table, long long& additions) {
    additions = 0;
    table.assign(n + 1, 0);
    if (n >= 1) table[1] = 1;

    for (int i = 2; i <= n; ++i) {
        table[i] = table[i - 1] + table[i - 2];
        additions++; // Basic operation: addition
    }
    return table[n];
}

// Approach 2: Space-Optimized DP - O(n) time, O(1) space
long long fibSpaceOptimized(int n, long long& additions) {
    additions = 0;
    if (n <= 1) return n;
    long long prev2 = 0, prev1 = 1, curr = 0;
    for (int i = 2; i <= n; ++i) {
        curr = prev1 + prev2;
        prev2 = prev1;
        prev1 = curr;
        additions++;
    }
    return curr;
}

// Approach 3: Plain Naive Recursion - O(2^n) time, O(n) stack space
long long fibNaiveRecursive(int n, long long& calls) {
    calls++; // Basic operation: recursive function call
    if (n <= 1) return n;
    return fibNaiveRecursive(n - 1, calls) + fibNaiveRecursive(n - 2, calls);
}

int main() {
    cout << "============================================================\n";
    cout << "  FIBONACCI SEQUENCE - DYNAMIC PROGRAMMING vs. RECURSION    \n";
    cout << "============================================================\n\n";

    // ------------------------------------------------------------------------
    // Test Case 1: Small Input n = 7 (Matches Hand Trace)
    // ------------------------------------------------------------------------
    cout << "[Test Case 1] Hand-Trace Verification (n = 7)\n";
    cout << "------------------------------------------------------------\n";
    int n1 = 7;
    vector<long long> table;
    long long dpOps = 0, recCalls = 0;
    long long val1 = fibTabulation(n1, table, dpOps);
    fibNaiveRecursive(n1, recCalls);

    cout << "DP Table F[0..7]:\n  i    : ";
    for (int i = 0; i <= n1; ++i) cout << setw(4) << i;
    cout << "\n  F[i] : ";
    for (int i = 0; i <= n1; ++i) cout << setw(4) << table[i];
    cout << "\n\nF(7) = " << val1 << "\n";
    cout << "DP Additions       : " << dpOps << "\n";
    cout << "Recursive Calls    : " << recCalls << "\n\n";

    // ------------------------------------------------------------------------
    // Test Case 2 & 3: Growth Comparison Benchmark (n = 7, 15, 25, 35, 40)
    // ------------------------------------------------------------------------
    cout << "[Test Case 2] Performance Benchmark: DP vs. Plain Recursion\n";
    cout << "------------------------------------------------------------\n";
    cout << left << setw(6) << "n"
         << setw(14) << "F(n)"
         << setw(10) << "DP Ops"
         << setw(14) << "DP Time(us)"
         << setw(16) << "Rec Calls"
         << "Rec Time(ms)\n";
    cout << string(72, '-') << "\n";

    vector<int> testInputs = {7, 15, 25, 35, 40};
    for (int n : testInputs) {
        long long ops = 0;
        auto t1 = chrono::high_resolution_clock::now();
        long long ansDP = fibSpaceOptimized(n, ops);
        auto t2 = chrono::high_resolution_clock::now();
        double dpMicros = chrono::duration<double, micro>(t2 - t1).count();

        long long calls = 0;
        auto t3 = chrono::high_resolution_clock::now();
        long long ansRec = fibNaiveRecursive(n, calls);
        auto t4 = chrono::high_resolution_clock::now();
        double recMillis = chrono::duration<double, milli>(t4 - t3).count();

        (void)ansRec;
        cout << left << setw(6) << n
             << setw(14) << ansDP
             << setw(10) << ops
             << setw(14) << fixed << setprecision(2) << dpMicros
             << setw(16) << calls
             << fixed << setprecision(3) << recMillis << "\n";
    }

    // ------------------------------------------------------------------------
    // Test Case 3: Large Input n = 60 (Instant in DP, infeasible in Recursion)
    // ------------------------------------------------------------------------
    cout << "\n[Test Case 3] Large Input (n = 60) - Space-Optimized DP Only\n";
    cout << "------------------------------------------------------------\n";
    long long ops60 = 0;
    auto tStart = chrono::high_resolution_clock::now();
    long long ans60 = fibSpaceOptimized(60, ops60);
    auto tEnd = chrono::high_resolution_clock::now();
    double us60 = chrono::duration<double, micro>(tEnd - tStart).count();
    cout << "F(60) = " << ans60 << "\n";
    cout << "DP Additions : " << ops60 << "  (Time: " << fixed << setprecision(2) << us60 << " us)\n";
    cout << "Note: Naive recursion for n=60 would require ~3.1 trillion calls!\n";

    return 0;
}
