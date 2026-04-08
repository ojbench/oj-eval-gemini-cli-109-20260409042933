#include <iostream>
#include <vector>

using namespace std;

const int MOD = 1e9 + 7;

int main() {
    // Optimize standard I/O operations for speed
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    if (!(cin >> n)) return 0;

    vector<vector<int>> A(n + 1, vector<int>(n + 1));
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= n; ++j) {
            cin >> A[i][j];
        }
    }

    // f[i][j] stores the number of non-crossing spanning trees on vertices i...j
    vector<vector<long long>> f(n + 1, vector<long long>(n + 1, 0));
    // g[i][j] stores the number of non-crossing spanning forests on i...j with exactly two trees,
    // one containing i and one containing j.
    vector<vector<long long>> g(n + 1, vector<long long>(n + 1, 0));

    // Base cases: a single vertex is a valid spanning tree of itself
    for (int i = 1; i <= n; ++i) {
        f[i][i] = 1;
    }

    // DP over the length of the interval
    for (int len = 2; len <= n; ++len) {
        for (int i = 1; i <= n - len + 1; ++i) {
            int j = i + len - 1;
            
            // Compute g[i][j]
            // The forest of two trees can be split at some k, where i...k forms the tree containing i,
            // and k+1...j forms the tree containing j.
            unsigned long long sum_g = 0;
            for (int k = i; k < j; ++k) {
                sum_g += 1ULL * f[i][k] * f[k + 1][j];
                if (sum_g >= 17000000000000000000ULL) {
                    sum_g %= MOD;
                }
            }
            g[i][j] = sum_g % MOD;

            // Compute f[i][j]
            // The spanning tree on i...j can be formed by taking a forest of two trees on i...k
            // (one containing i, one containing k) and adding the edge (i, k), then attaching
            // a spanning tree on k...j at vertex k.
            unsigned long long sum_f = 0;
            for (int k = i + 1; k <= j; ++k) {
                if (A[i][k]) {
                    sum_f += 1ULL * g[i][k] * f[k][j];
                    if (sum_f >= 17000000000000000000ULL) {
                        sum_f %= MOD;
                    }
                }
            }
            f[i][j] = sum_f % MOD;
        }
    }

    cout << f[1][n] << "\n";

    return 0;
}
