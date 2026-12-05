#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int INF = 1e9;

// 1. Recursividad ingenua: O(m^V)
int cambioRec(const vector<int>& monedas, int V) {
    if (V == 0) return 0;
    int res = INF;
    for (int m : monedas) {
        if (m <= V) {
            int sub = cambioRec(monedas, V - m);
            if (sub != INF) res = min(res, sub + 1);
        }
    }
    return res;
}

// 2. Memoización: O(V * m)
int cambioMemoUtil(const vector<int>& monedas, int V, vector<int>& dp) {
    if (V == 0) return 0;
    if (dp[V] != -1) return dp[V];
    int res = INF;
    for (int m : monedas) {
        if (m <= V) {
            int sub = cambioMemoUtil(monedas, V - m, dp);
            if (sub != INF) res = min(res, sub + 1);
        }
    }
    return dp[V] = res;
}

int cambioMemo(const vector<int>& monedas, int V) {
    vector<int> dp(V + 1, -1);
    return cambioMemoUtil(monedas, V, dp);
}

// 3. Tabulación: O(V * m)
int cambioTab(const vector<int>& monedas, int V) {
    vector<int> dp(V + 1, INF);
    dp[0] = 0;
    for (int i = 1; i <= V; ++i) {
        for (int m : monedas) {
            if (m <= i && dp[i - m] != INF)
                dp[i] = min(dp[i], dp[i - m] + 1);
        }
    }
    return dp[V];
}

int main() {
    vector<int> monedas = {1, 5, 6, 9};
    int V = 11;

    int r1 = cambioRec(monedas, V);
    int r2 = cambioMemo(monedas, V);
    int r3 = cambioTab(monedas, V);

    cout << "Recursiva:   " << (r1 == INF ? -1 : r1) << endl;
    cout << "Memoizacion: " << (r2 == INF ? -1 : r2) << endl;
    cout << "Tabulacion:  " << (r3 == INF ? -1 : r3) << endl;

    return 0;
}