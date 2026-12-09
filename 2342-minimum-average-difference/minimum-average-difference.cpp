class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        int n = nums.size();
        long long total = 0;
        for (int x : nums) total += x;

        long long prefix = 0;
        long long bestDiff = LLONG_MAX;
        int bestIndex = 0;

        for (int i = 0; i < n; ++i) {
            prefix += nums[i];

            long long leftAvg = prefix / (i + 1);

            long long rightAvg = 0;
            if (i + 1 < n) {
                long long rightSum = total - prefix;
                rightAvg = rightSum / (n - i - 1);
            }

            long long diff = llabs(leftAvg - rightAvg);

            if (diff < bestDiff) {
                bestDiff = diff;
                bestIndex = i;
            }
        }

        return bestIndex;
    }
};