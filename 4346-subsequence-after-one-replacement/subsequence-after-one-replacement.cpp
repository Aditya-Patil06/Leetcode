class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = s.size(), m = t.size();
        const int INF = 1e9;

        // nextPos[i][c] = smallest index >= i in t where character c occurs, or INF
        vector<array<int, 26>> nextPos(m + 2);
        for (int c = 0; c < 26; ++c) nextPos[m + 1][c] = INF;
        nextPos[m] = nextPos[m + 1];
        for (int i = m - 1; i >= 0; --i) {
            nextPos[i] = nextPos[i + 1];
            nextPos[i][t[i] - 'a'] = i;
        }

        // prevPos[i][c] = largest index <= i - 1 in t where character c occurs, or -1
        vector<array<int, 26>> prevPos(m + 1);
        for (int c = 0; c < 26; ++c) prevPos[0][c] = -1;
        for (int i = 1; i <= m; ++i) {
            prevPos[i] = prevPos[i - 1];
            prevPos[i][t[i - 1] - 'a'] = i - 1;
        }

        // left[i] = smallest index in t immediately after matching s[0..i-1]
        vector<int> left(n + 1, INF);
        left[0] = 0;
        for (int i = 1; i <= n; ++i) {
            char c = s[i - 1];
            int start = left[i - 1];
            if (start > m) {
                left[i] = INF;
                continue;
            }
            int pos = nextPos[start][c - 'a'];
            left[i] = (pos == INF) ? INF : pos + 1;
        }

        // right[i] = largest index in t where s[i] can be matched when matching
        // the suffix s[i..n-1] backwards, or -1 if impossible
        vector<int> right(n + 1, -1);
        right[n] = m;
        for (int i = n - 1; i >= 0; --i) {
            char c = s[i];
            int end = right[i + 1];
            if (end <= 0) {
                right[i] = -1;
                continue;
            }
            right[i] = prevPos[end][c - 'a'];
        }

        // Case 0: no replacement needed
        if (left[n] <= m) return true;

        // Case 1: replace exactly one character at index p
        for (int p = 0; p < n; ++p) {
            if (left[p] < m && right[p + 1] > left[p]) {
                return true;
            }
        }

        return false;
    }
};