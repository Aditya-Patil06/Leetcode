class Solution {
public:
    int countPyramids(vector<vector<int>>& grid) {
        auto countTopApex = [&](vector<vector<int>>& g) -> long long {
            int m = g.size(), n = g[0].size();
            vector<vector<int>> dp(m, vector<int>(n, 0));
            long long total = 0;

            for (int i = m - 1; i >= 0; --i) {
                for (int j = 0; j < n; ++j) {
                    if (g[i][j] == 0) continue;

                    if (i == m - 1) {
                        dp[i][j] = 1;
                    } else {
                        int left  = (j > 0)     ? dp[i + 1][j - 1] : 0;
                        int mid   =               dp[i + 1][j];
                        int right = (j + 1 < n) ? dp[i + 1][j + 1] : 0;

                        dp[i][j] = 1 + min({left, mid, right});
                    }

                    // Heights 2, 3, ..., dp[i][j] all form valid pyramids.
                    if (dp[i][j] > 1) {
                        total += dp[i][j] - 1;
                    }
                }
            }

            return total;
        };

        long long ans = countTopApex(grid);

        // Reversing the rows turns inverse pyramids into normal pyramids.
        vector<vector<int>> reversedGrid = grid;
        reverse(reversedGrid.begin(), reversedGrid.end());
        ans += countTopApex(reversedGrid);

        return static_cast<int>(ans);
    }
};