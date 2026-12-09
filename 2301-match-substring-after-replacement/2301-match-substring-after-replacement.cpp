class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        // allowed[c] contains all characters c can become in one replacement.
        unordered_map<char, unordered_set<char>> allowed;
        for (auto& p : mappings) {
            allowed[p[0]].insert(p[1]);
        }

        int n = s.size(), m = sub.size();

        for (int start = 0; start + m <= n; ++start) {
            bool ok = true;

            for (int j = 0; j < m; ++j) {
                char a = sub[j];
                char b = s[start + j];

                if (a == b) continue;

                auto it = allowed.find(a);
                if (it == allowed.end() || !it->second.count(b)) {
                    ok = false;
                    break;
                }
            }

            if (ok) return true;
        }

        return false;
    }
};