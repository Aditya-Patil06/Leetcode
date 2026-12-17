class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();
        if (n <= 2) return n;

        vector<long long> diff(n - 1);
        for (int i = 0; i + 1 < n; ++i) {
            diff[i] = (long long)nums[i + 1] - nums[i];
        }

        struct Run {
            long long val;
            int start, end, len;
        };

        vector<Run> runs;
        for (int i = 0; i < (int)diff.size(); ++i) {
            int start = i;
            while (i + 1 < (int)diff.size() && diff[i + 1] == diff[start]) {
                ++i;
            }
            runs.push_back({diff[start], start, i, i - start + 1});
        }

        int ans = 1;

        // Case 0: no replacement needed
        for (auto& r : runs) {
            ans = max(ans, r.len + 1);
        }

        // Change an endpoint of the chosen subarray:
        // one extra difference can be added to either side of a run.
        for (auto& r : runs) {
            if (r.start > 0 || r.end + 1 < (int)diff.size()) {
                ans = max(ans, r.len + 2);
            }
        }

        // Change an interior element:
        // it modifies two consecutive differences.
        for (auto& r : runs) {
            // Extend the run by two differences on the left.
            if (r.start >= 2 &&
                diff[r.start - 2] + diff[r.start - 1] == 2LL * r.val) {
                ans = max(ans, r.len + 3);
            }

            // Extend the run by two differences on the right.
            if (r.end + 2 < (int)diff.size() &&
                diff[r.end + 1] + diff[r.end + 2] == 2LL * r.val) {
                ans = max(ans, r.len + 3);
            }

            // Join two runs with the same value, separated by two differences.
            int b = r.end;
            if (b + 3 < (int)diff.size() &&
                diff[b + 3] == r.val &&
                diff[b + 1] + diff[b + 2] == 2LL * r.val) {

                int c = b + 3;
                while (c < (int)diff.size() && diff[c] == r.val) {
                    ++c;
                }
                int rightLen = c - (b + 3);
                ans = max(ans, r.len + rightLen + 3);
            }
        }

        return min(ans, n);
    }
};