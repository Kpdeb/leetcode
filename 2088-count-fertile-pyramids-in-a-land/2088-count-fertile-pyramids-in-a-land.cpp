class Solution {
public:
    int countPyramids(vector<vector<int>>& grid) {
        int m = grid.size();
        int n = grid[0].size();

        vector<vector<int>> dp(m, vector<int>(n, 0));
        int ans = 0;

        // Normal pyramids (pointing down)
        for (int i = m - 1; i >= 0; i--) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 1 && j > 0 && j < n - 1) {
                    dp[i][j] = 1 + min({
                        dp[i + 1 < m ? i + 1 : i][j - 1],
                        dp[i + 1 < m ? i + 1 : i][j],
                        dp[i + 1 < m ? i + 1 : i][j + 1]
                    });
                    ans += dp[i][j] - 1;
                } else {
                    dp[i][j] = grid[i][j];
                }
            }
        }

        // Inverted pyramids (pointing up)
        vector<vector<int>> dp2(m, vector<int>(n, 0));

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 1 && j > 0 && j < n - 1) {
                    dp2[i][j] = 1 + min({
                        dp2[i - 1 >= 0 ? i - 1 : i][j - 1],
                        dp2[i - 1 >= 0 ? i - 1 : i][j],
                        dp2[i - 1 >= 0 ? i - 1 : i][j + 1]
                    });
                    ans += dp2[i][j] - 1;
                } else {
                    dp2[i][j] = grid[i][j];
                }
            }
        }

        return ans;
    }
};