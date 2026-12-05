#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <climits>
#include <chrono>

using namespace std;
using namespace std::chrono;

// ==========================================
// 1. PROBLEMA DE LA MOCHILA (0/1 Knapsack)
// ==========================================
int mochilaRec(int W, const vector<int>& wt, const vector<int>& val, int n) {
    if (n == 0 || W == 0) return 0;
    if (wt[n - 1] > W)
        return mochilaRec(W, wt, val, n - 1);
    return max(val[n - 1] + mochilaRec(W - wt[n - 1], wt, val, n - 1),
               mochilaRec(W, wt, val, n - 1));
}

int mochilaMemoUtil(int W, const vector<int>& wt, const vector<int>& val, int n, vector<vector<int>>& dp) {
    if (n == 0 || W == 0) return 0;
    if (dp[n][W] != -1) return dp[n][W];
    if (wt[n - 1] > W)
        return dp[n][W] = mochilaMemoUtil(W, wt, val, n - 1, dp);
    return dp[n][W] = max(val[n - 1] + mochilaMemoUtil(W - wt[n - 1], wt, val, n - 1, dp),
                          mochilaMemoUtil(W, wt, val, n - 1, dp));
}

int mochilaMemo(int W, const vector<int>& wt, const vector<int>& val, int n) {
    vector<vector<int>> dp(n + 1, vector<int>(W + 1, -1));
    return mochilaMemoUtil(W, wt, val, n, dp);
}

int mochilaTab(int W, const vector<int>& wt, const vector<int>& val, int n) {
    vector<vector<int>> dp(n + 1, vector<int>(W + 1, 0));
    for (int i = 1; i <= n; ++i) {
        for (int w = 1; w <= W; ++w) {
            if (wt[i - 1] <= w)
                dp[i][w] = max(val[i - 1] + dp[i - 1][w - wt[i - 1]], dp[i - 1][w]);
            else
                dp[i][w] = dp[i - 1][w];
        }
    }
    return dp[n][W];
}

// ==========================================
// 2. CAMBIO DE MONEDAS (Coin Change - Mínimo)
// ==========================================
int cambioRec(const vector<int>& monedas, int V) {
    if (V == 0) return 0;
    int res = INT_MAX;
    for (int m : monedas) {
        if (m <= V) {
            int sub_res = cambioRec(monedas, V - m);
            if (sub_res != INT_MAX && sub_res + 1 < res)
                res = sub_res + 1;
        }
    }
    return res;
}

int cambioMemoUtil(const vector<int>& monedas, int V, vector<int>& dp) {
    if (V == 0) return 0;
    if (dp[V] != -1) return dp[V];
    int res = INT_MAX;
    for (int m : monedas) {
        if (m <= V) {
            int sub_res = cambioMemoUtil(monedas, V - m, dp);
            if (sub_res != INT_MAX && sub_res + 1 < res)
                res = sub_res + 1;
        }
    }
    return dp[V] = res;
}

int cambioMemo(const vector<int>& monedas, int V) {
    vector<int> dp(V + 1, -1);
    return cambioMemoUtil(monedas, V, dp);
}

int cambioTab(const vector<int>& monedas, int V) {
    vector<int> dp(V + 1, INT_MAX);
    dp[0] = 0;
    for (int i = 1; i <= V; ++i) {
        for (int m : monedas) {
            if (m <= i && dp[i - m] != INT_MAX)
                dp[i] = min(dp[i], dp[i - m] + 1);
        }
    }
    return dp[V];
}

// ==========================================
// 3. LCSq (Subsecuencia) y LCS (Substring)
// ==========================================
int lcsqRec(const string& X, const string& Y, int m, int n) {
    if (m == 0 || n == 0) return 0;
    if (X[m - 1] == Y[n - 1])
        return 1 + lcsqRec(X, Y, m - 1, n - 1);
    return max(lcsqRec(X, Y, m, n - 1), lcsqRec(X, Y, m - 1, n));
}

int lcsqMemoUtil(const string& X, const string& Y, int m, int n, vector<vector<int>>& dp) {
    if (m == 0 || n == 0) return 0;
    if (dp[m][n] != -1) return dp[m][n];
    if (X[m - 1] == Y[n - 1])
        return dp[m][n] = 1 + lcsqMemoUtil(X, Y, m - 1, n - 1, dp);
    return dp[m][n] = max(lcsqMemoUtil(X, Y, m, n - 1, dp), lcsqMemoUtil(X, Y, m - 1, n, dp));
}

int lcsqMemo(const string& X, const string& Y) {
    int m = static_cast<int>(X.size()), n = static_cast<int>(Y.size());
    vector<vector<int>> dp(m + 1, vector<int>(n + 1, -1));
    return lcsqMemoUtil(X, Y, m, n, dp);
}

int lcsqTab(const string& X, const string& Y) {
    int m = static_cast<int>(X.size()), n = static_cast<int>(Y.size());
    vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));
    for (int i = 1; i <= m; ++i) {
        for (int j = 1; j <= n; ++j) {
            if (X[i - 1] == Y[j - 1]) dp[i][j] = 1 + dp[i - 1][j - 1];
            else dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
        }
    }
    return dp[m][n];
}

int lcsRec(const string& X, const string& Y, int m, int n, int count) {
    if (m == 0 || n == 0) return count;
    int res = count;
    if (X[m - 1] == Y[n - 1])
        res = lcsRec(X, Y, m - 1, n - 1, count + 1);
    return max({res, lcsRec(X, Y, m, n - 1, 0), lcsRec(X, Y, m - 1, n, 0)});
}

int lcsMemoUtil(const string& X, const string& Y, int i, int j, vector<vector<int>>& dp, int& maxLen) {
    if (i == 0 || j == 0) return 0;
    if (dp[i][j] != -1) return dp[i][j];
    lcsMemoUtil(X, Y, i - 1, j, dp, maxLen);
    lcsMemoUtil(X, Y, i, j - 1, dp, maxLen);
    if (X[i - 1] == Y[j - 1]) {
        dp[i][j] = 1 + lcsMemoUtil(X, Y, i - 1, j - 1, dp, maxLen);
        maxLen = max(maxLen, dp[i][j]);
    } else {
        dp[i][j] = 0;
    }
    return dp[i][j];
}

int lcsMemo(const string& X, const string& Y) {
    int m = static_cast<int>(X.size()), n = static_cast<int>(Y.size()), maxLen = 0;
    vector<vector<int>> dp(m + 1, vector<int>(n + 1, -1));
    lcsMemoUtil(X, Y, m, n, dp, maxLen);
    return maxLen;
}

int lcsTab(const string& X, const string& Y) {
    int m = static_cast<int>(X.size()), n = static_cast<int>(Y.size()), maxLen = 0;
    vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));
    for (int i = 1; i <= m; ++i) {
        for (int j = 1; j <= n; ++j) {
            if (X[i - 1] == Y[j - 1]) {
                dp[i][j] = 1 + dp[i - 1][j - 1];
                maxLen = max(maxLen, dp[i][j]);
            }
        }
    }
    return maxLen;
}

// ==========================================
// MEDICIÓN DE TIEMPOS Y MAIN
// ==========================================
template <typename Func>
void medirTiempo(const string& nombre, Func f) {
    auto inicio = high_resolution_clock::now();
    int res = f();
    auto fin = high_resolution_clock::now();
    auto duracion = duration_cast<microseconds>(fin - inicio).count();
    cout << nombre << " -> Resultado: " << res << " | Tiempo: " << duracion << " us\n";
}

int main() {
    cout << "=== 1. MOCHILA (Prueba de Optimalidad vs Voraz y Estres) ===\n";
    vector<int> wt = {10, 20, 30, 15, 25, 12, 18, 22, 14, 16, 11, 19, 23, 27, 21, 13, 17, 24, 26, 28, 29, 31, 32, 33, 34};
    vector<int> val = {60, 100, 120, 70, 110, 50, 80, 95, 65, 75, 55, 85, 105, 115, 90, 62, 78, 108, 112, 118, 122, 125, 130, 135, 140};
    int W = 100, n = static_cast<int>(wt.size());
    medirTiempo("Mochila Recursiva  ", [&]() { return mochilaRec(W, wt, val, n); });
    medirTiempo("Mochila Memoizacion", [&]() { return mochilaMemo(W, wt, val, n); });
    medirTiempo("Mochila Tabulacion ", [&]() { return mochilaTab(W, wt, val, n); });

    cout << "\n=== 2. CAMBIO (Monedas no canonicas: {1, 3, 4}, Monto: 36) ===\n";
    vector<int> monedas = {1, 3, 4};
    int V = 36; 
    medirTiempo("Cambio Recursivo   ", [&]() { return cambioRec(monedas, V); });
    medirTiempo("Cambio Memoizacion ", [&]() { return cambioMemo(monedas, V); });
    medirTiempo("Cambio Tabulacion  ", [&]() { return cambioTab(monedas, V); });

    cout << "\n=== 3. LCSq y LCS (Cadenas sin coincidencias: peor caso recursivo) ===\n";
    // Nota: Se redujo el tamaño a 9 caracteres para que lcsRec O(3^(m+n)) termine en ~1-2 segundos
    string s1 = "ABCDEFGHI";
    string s2 = "PQRSTUVWX";
    medirTiempo("LCSq Recursivo     ", [&]() { return lcsqRec(s1, s2, static_cast<int>(s1.size()), static_cast<int>(s2.size())); });
    medirTiempo("LCSq Memoizacion   ", [&]() { return lcsqMemo(s1, s2); });
    medirTiempo("LCSq Tabulacion    ", [&]() { return lcsqTab(s1, s2); });

    medirTiempo("LCS Recursivo      ", [&]() { return lcsRec(s1, s2, static_cast<int>(s1.size()), static_cast<int>(s2.size()), 0); });
    medirTiempo("LCS Memoizacion    ", [&]() { return lcsMemo(s1, s2); });
    medirTiempo("LCS Tabulacion     ", [&]() { return lcsTab(s1, s2); });

    return 0;
}
