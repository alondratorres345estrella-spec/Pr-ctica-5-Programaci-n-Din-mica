#include <iostream>
#include <string>
#include <vector>
#include <algorithm> // Necesario para std::max

using namespace std;

// 1. Recursividad Ingenua: O(2^(n+m))
int lcsqRec(const string& X, const string& Y, int m, int n) {
    if (m == 0 || n == 0) return 0;
    if (X[m - 1] == Y[n - 1])
        return 1 + lcsqRec(X, Y, m - 1, n - 1);
    return max(lcsqRec(X, Y, m, n - 1), lcsqRec(X, Y, m - 1, n));
}

// 2. Memoización: O(m * n)
int lcsqMemoUtil(const string& X, const string& Y, int m, int n, vector<vector<int>>& dp) {
    if (m == 0 || n == 0) return 0;
    if (dp[m][n] != -1) return dp[m][n];
    if (X[m - 1] == Y[n - 1])
        return dp[m][n] = 1 + lcsqMemoUtil(X, Y, m - 1, n - 1, dp);
    return dp[m][n] = max(lcsqMemoUtil(X, Y, m, n - 1, dp), lcsqMemoUtil(X, Y, m - 1, n, dp));
}

int lcsqMemo(const string& X, const string& Y) {
    int m = static_cast<int>(X.size());
    int n = static_cast<int>(Y.size());
    vector<vector<int>> dp(m + 1, vector<int>(n + 1, -1));
    return lcsqMemoUtil(X, Y, m, n, dp);
}

// 3. Tabulación: O(m * n)
int lcsqTab(const string& X, const string& Y) {
    int m = static_cast<int>(X.size());
    int n = static_cast<int>(Y.size());
    vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));

    for (int i = 1; i <= m; ++i) {
        for (int j = 1; j <= n; ++j) {
            if (X[i - 1] == Y[j - 1])
                dp[i][j] = 1 + dp[i - 1][j - 1];
            else
                dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
        }
    }
    return dp[m][n];
}

// Función principal de prueba
int main() {
    string X = "AGGTAB";
    string Y = "GXTXAYB";

    cout << "Recursivo:  " << lcsqRec(X, Y, static_cast<int>(X.size()), static_cast<int>(Y.size())) << "\n";
    cout << "Memoizacion: " << lcsqMemo(X, Y) << "\n";
    cout << "Tabulacion:  " << lcsqTab(X, Y) << "\n";

    return 0;
}
