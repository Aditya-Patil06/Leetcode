class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = lights.size();
        vector<int> diff(n + 1, 0);

        // Mark coverage from existing working bulbs.
        for (int i = 0; i < n; ++i) {
            int v = lights[i];
            if (v == 0) continue;

            int L = max(0, i - v);
            int R = min(n - 1, i + v);

            diff[L] += 1;
            diff[R + 1] -= 1;
        }

        vector<bool> covered(n, false);
        int active = 0;
        for (int i = 0; i < n; ++i) {
            active += diff[i];
            covered[i] = (active > 0);
        }

        int ans = 0;
        int coveredUntil = -1;

        for (int i = 0; i < n; ++i) {
            if (covered[i] || i <= coveredUntil) continue;

            // Leftmost uncovered position is i.
            // Place a new bulb as far right as possible while still covering i.
            ++ans;
            coveredUntil = min(n - 1, i + 2);
        }

        return ans;
    }
};