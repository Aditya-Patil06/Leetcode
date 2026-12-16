class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int n = nums.size();
        if (n == 1) return 1;

        // left[i] = length of the longest non-decreasing subarray ending at i
        vector<int> left(n, 1);
        for (int i = 1; i < n; ++i) {
            if (nums[i - 1] <= nums[i]) {
                left[i] = left[i - 1] + 1;
            }
        }

        // right[i] = length of the longest non-decreasing subarray starting at i
        vector<int> right(n, 1);
        for (int i = n - 2; i >= 0; --i) {
            if (nums[i] <= nums[i + 1]) {
                right[i] = right[i + 1] + 1;
            }
        }

        int ans = 1;

        // Case: no replacement
        for (int i = 0; i < n; ++i) {
            ans = max(ans, left[i]);
        }

        // Case: replace nums[i]
        for (int i = 0; i < n; ++i) {
            int leftLen = (i > 0) ? left[i - 1] : 0;
            int rightLen = (i + 1 < n) ? right[i + 1] : 0;

            // Use only the left side plus the replaced element
            ans = max(ans, leftLen + 1);

            // Use only the right side plus the replaced element
            ans = max(ans, rightLen + 1);

            // Bridge both sides by replacing nums[i]
            if (i > 0 && i + 1 < n && nums[i - 1] <= nums[i + 1]) {
                ans = max(ans, leftLen + 1 + rightLen);
            }
        }

        return ans;
    }
};