#include <iostream>
#include <string>
#include <vector>
#include <algorithm> // Necesario para std::max con lista {a, b, c}

using namespace std;

// 1. Recursividad Ingenua: O(3^(m+n))
int lcsRec(const string& X, const string& Y, int m, int n, int count) {
    if (m == 0 || n == 0) return count;
    int res = count;
    if (X[m - 1] == Y[n - 1])
        res = lcsRec(X, Y, m - 1, n - 1, count + 1);
    return max({res, lcsRec(X, Y, m, n - 1, 0), lcsRec(X, Y, m - 1, n, 0)});
}

// 2. Memoización: O(m * n)
int lcsMemoUtil(const string& X, const string& Y, int i, int j, vector<vector<int>>& dp, int& maxLen) {
    if (i == 0 || j == 0) return 0;
    if (dp[i][j] != -1) return dp[i][j];
    
    // Exploramos los subproblemas adyacentes para asegurar que se evalúen todos los pares (i, j)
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
    int m = static_cast<int>(X.size());
    int n = static_cast<int>(Y.size());
    int maxLen = 0;
    vector<vector<int>> dp(m + 1, vector<int>(n + 1, -1));
    lcsMemoUtil(X, Y, m, n, dp, maxLen);
    return maxLen;
}

// 3. Tabulación: O(m * n)
int lcsTab(const string& X, const string& Y) {
    int m = static_cast<int>(X.size());
    int n = static_cast<int>(Y.size());
    int maxLen = 0;
    vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));
    
    for (int i = 1; i <= m; ++i) {
        for (int j = 1; j <= n; ++j) {
            if (X[i - 1] == Y[j - 1]) {
                dp[i][j] = 1 + dp[i - 1][j - 1];
                maxLen = max(maxLen, dp[i][j]);
            }
            // No hace falta el 'else { dp[i][j] = 0; }' porque la matriz ya se inicializó en 0
        }
    }
    return maxLen;
}

int main() {
    string X = "ABCDGH";
    string Y = "ACDGHR";

    // Resultado esperado: 4 (corresponde a "CDGH")
    cout << "Recursivo:   " << lcsRec(X, Y, static_cast<int>(X.size()), static_cast<int>(Y.size()), 0) << "\n";
    cout << "Memoizacion: " << lcsMemo(X, Y) << "https://www.onlinegdb.com/online_c++_compiler#tab-stdin\n";
    cout << "Tabulacion:  " << lcsTab(X, Y) << "\n";

    return 0;
}
