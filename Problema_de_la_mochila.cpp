#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// 1. Recursividad ingenua: O(2^n)
int mochilaRec(int W, const vector<int>& wt, const vector<int>& val, int n) {
    if (n == 0 || W == 0) return 0;
    if (wt[n - 1] > W)
        return mochilaRec(W, wt, val, n - 1);
    return max(
        val[n - 1] + mochilaRec(W - wt[n - 1], wt, val, n - 1),
        mochilaRec(W, wt, val, n - 1)
    );
}

// 2. Memoización (Top-Down): O(n * W)
int mochilaMemoUtil(int W, const vector<int>& wt, const vector<int>& val, int n, vector<vector<int>>& dp) {
    if (n == 0 || W == 0) return 0;
    if (dp[n][W] != -1) return dp[n][W];
    if (wt[n - 1] > W)
        return dp[n][W] = mochilaMemoUtil(W, wt, val, n - 1, dp);
    return dp[n][W] = max(
        val[n - 1] + mochilaMemoUtil(W - wt[n - 1], wt, val, n - 1, dp),
        mochilaMemoUtil(W, wt, val, n - 1, dp)
    );
}

int mochilaMemo(int W, const vector<int>& wt, const vector<int>& val, int n) {
    vector<vector<int>> dp(n + 1, vector<int>(W + 1, -1));
    return mochilaMemoUtil(W, wt, val, n, dp);
}

// 3. Tabulación (Bottom-Up): O(n * W)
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

int main() {
    vector<int> val = {60, 100, 120};
    vector<int> wt  = {10, 20, 30};
    int W = 50;
    int n = val.size();

    cout << "Recursiva:    " << mochilaRec(W, wt, val, n)  << endl;
    cout << "Memoizacion:  " << mochilaMemo(W, wt, val, n) << endl;
    cout << "Tabulacion:   " << mochilaTab(W, wt, val, n)  << endl;

    return 0;
}