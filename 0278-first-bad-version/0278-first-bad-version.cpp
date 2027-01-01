class Solution {
public:
    int firstBadVersion(int n) {
        int lo = 1, hi = n;

        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;

            if (isBadVersion(mid)) {
                hi = mid;        // mid could be the first bad version
            } else {
                lo = mid + 1;    // first bad version is strictly after mid
            }
        }

        return lo;
    }
};