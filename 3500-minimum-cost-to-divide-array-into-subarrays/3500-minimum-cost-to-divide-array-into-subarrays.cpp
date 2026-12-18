class Solution {
    struct Line {
        long long m, b; // y = m*x + b
        long long eval(long long x) const {
            return m * x + b;
        }
    };

    // Slopes are added in strictly decreasing order.
    // Returns true if l2 is unnecessary.
    static bool bad(const Line& l1, const Line& l2, const Line& l3) {
        return (__int128)(l2.b - l1.b) * (l2.m - l3.m)
             >= (__int128)(l3.b - l2.b) * (l1.m - l2.m);
    }

public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = nums.size();

        // Prefix sums of nums and cost
        vector<long long> prefNums(n + 1, 0), prefCost(n + 1, 0);
        for (int i = 0; i < n; ++i) {
            prefNums[i + 1] = prefNums[i] + nums[i];
            prefCost[i + 1] = prefCost[i] + cost[i];
        }

        const long long INF = (1LL << 62);

        // prev[i] = min cost to partition first i elements into j-1 subarrays
        vector<long long> prev(n + 1, INF), cur(n + 1, INF);
        prev[0] = 0;

        long long answer = INF;

        for (int j = 1; j <= n; ++j) {
            fill(cur.begin(), cur.end(), INF);
            deque<Line> hull;

            for (int i = j; i <= n; ++i) {
                // Add line for p = i - 1:
                // slope = -prefCost[p], intercept = prev[p]
                int p = i - 1;
                if (prev[p] < INF) {
                    Line ln{-prefCost[p], prev[p]};

                    while (hull.size() >= 2 &&
                           bad(hull[hull.size() - 2], hull.back(), ln)) {
                        hull.pop_back();
                    }
                    hull.push_back(ln);
                }

                // Query x = prefNums[i] + k * j
                long long x = prefNums[i] + 1LL * k * j;

                while (hull.size() >= 2 &&
                       hull[0].eval(x) >= hull[1].eval(x)) {
                    hull.pop_front();
                }

                if (!hull.empty()) {
                    cur[i] = x * prefCost[i] + hull.front().eval(x);
                }
            }

            prev.swap(cur);
            answer = min(answer, prev[n]);
        }

        return answer;
    }
};