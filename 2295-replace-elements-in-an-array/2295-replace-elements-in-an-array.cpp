class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        const int MAXV = 1000000;
        vector<int> pos(MAXV + 1, -1);

        for (int i = 0; i < (int)nums.size(); ++i) {
            pos[nums[i]] = i;
        }

        for (auto& op : operations) {
            int oldVal = op[0];
            int newVal = op[1];

            int idx = pos[oldVal];

            nums[idx] = newVal;
            pos[newVal] = idx;
            pos[oldVal] = -1;
        }

        return nums;
    }
};