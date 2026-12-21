class Solution {
    string a, b;
    int n, m;

    // memo[i][j][diff] = result for prefixes a[0..i) and b[0..j)
    // diff = (characters accounted by a) - (characters accounted by b)
    vector<vector<unordered_map<int, char>>> memo;

    bool dfs(int i, int j, int diff) {
        if (i == n && j == m) return diff == 0;

        auto &mp = memo[i][j];
        auto it = mp.find(diff);
        if (it != mp.end()) return it->second;

        bool ok = false;

        if (diff == 0) {
            // Parse a number from s1
            if (i < n && isdigit(a[i])) {
                int val = 0;
                for (int k = i; k < n && k < i + 3 && isdigit(a[k]); ++k) {
                    val = val * 10 + (a[k] - '0');
                    if (dfs(k + 1, j, diff + val)) {
                        ok = true;
                        break;
                    }
                }
            }

            // Parse a number from s2
            if (!ok && j < m && isdigit(b[j])) {
                int val = 0;
                for (int k = j; k < m && k < j + 3 && isdigit(b[k]); ++k) {
                    val = val * 10 + (b[k] - '0');
                    if (dfs(i, k + 1, diff - val)) {
                        ok = true;
                        break;
                    }
                }
            }

            // Match two letters
            if (!ok && i < n && j < m &&
                !isdigit(a[i]) && !isdigit(b[j]) && a[i] == b[j]) {
                ok = dfs(i + 1, j + 1, 0);
            }
        } else if (diff > 0) {
            // s1 is ahead; s2 must catch up
            if (j < m) {
                if (isdigit(b[j])) {
                    int val = 0;
                    for (int k = j; k < m && k < j + 3 && isdigit(b[k]); ++k) {
                        val = val * 10 + (b[k] - '0');
                        if (dfs(i, k + 1, diff - val)) {
                            ok = true;
                            break;
                        }
                    }
                } else {
                    ok = dfs(i, j + 1, diff - 1);
                }
            }
        } else {
            // s2 is ahead; s1 must catch up
            if (i < n) {
                if (isdigit(a[i])) {
                    int val = 0;
                    for (int k = i; k < n && k < i + 3 && isdigit(a[k]); ++k) {
                        val = val * 10 + (a[k] - '0');
                        if (dfs(k + 1, j, diff + val)) {
                            ok = true;
                            break;
                        }
                    }
                } else {
                    ok = dfs(i + 1, j, diff + 1);
                }
            }
        }

        mp[diff] = ok ? 1 : 0;
        return ok;
    }

public:
    bool possiblyEquals(string s1, string s2) {
        a = s1;
        b = s2;
        n = a.size();
        m = b.size();

        memo.assign(n + 1, vector<unordered_map<int, char>>(m + 1));
        return dfs(0, 0, 0);
    }
};