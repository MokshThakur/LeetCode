class Solution {
public:
    int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
        int total = 1 << n;

        // Prerequisite mask for every node.
        vector<int> need(n, 0);

        for (auto& edge : edges) {
            int u = edge[0];
            int v = edge[1];

            need[v] |= (1 << u);
        }

        // dp[mask] = maximum profit for the selected nodes.
        vector<int> dp(total, -1);
        dp[0] = 0;

        for (int mask = 0; mask < total; mask++) {
            if (dp[mask] == -1)
                continue;

            int position = __builtin_popcount((unsigned)mask) + 1;

            for (int i = 0; i < n; i++) {
                // Skip already selected nodes.
                if (mask & (1 << i))
                    continue;

                // All prerequisites must be selected.
                if ((mask & need[i]) == need[i]) {
                    int newMask = mask | (1 << i);

                    dp[newMask] = max(
                        dp[newMask],
                        dp[mask] + score[i] * position
                    );
                }
            }
        }

        return dp[total - 1];
    }
};