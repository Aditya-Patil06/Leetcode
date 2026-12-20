class Solution {
public:
    long long subArrayRanges(vector<int>& nums) {
        int n = nums.size();
        long long ans = 0;

        for (int i = 0; i < n; ++i) {
            long long mn = nums[i];
            long long mx = nums[i];

            for (int j = i; j < n; ++j) {
                mn = min(mn, (long long)nums[j]);
                mx = max(mx, (long long)nums[j]);
                ans += mx - mn;
            }
        }

        return ans;
    }
};