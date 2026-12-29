class Solution {
public:
    int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
        int totalMasks = 1 << n;

        // prereq[v] = bitmask of all nodes that must appear before v
        vector<int> prereq(n, 0);
        for (auto& e : edges) {
            int u = e[0], v = e[1];
            prereq[v] |= (1 << u);
        }

        // dp[mask] = maximum profit after placing exactly the nodes in mask
        const long long NEG = -(1LL << 60);
        vector<long long> dp(totalMasks, NEG);
        dp[0] = 0;

        for (int mask = 0; mask < totalMasks; ++mask) {
            if (dp[mask] == NEG) continue;

            int pos = __builtin_popcount((unsigned)mask) + 1; // 1-based position

            for (int v = 0; v < n; ++v) {
                if (mask & (1 << v)) continue;

                // All prerequisites of v must already be placed
                if ((prereq[v] & mask) != prereq[v]) continue;

                int nextMask = mask | (1 << v);
                long long candidate = dp[mask] + 1LL * score[v] * pos;

                if (candidate > dp[nextMask]) {
                    dp[nextMask] = candidate;
                }
            }
        }

        return (int) dp[totalMasks - 1];
    }
};