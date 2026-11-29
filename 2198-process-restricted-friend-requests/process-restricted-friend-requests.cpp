class Solution {
public:
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        vector<int> parent(n), rank(n, 0);
        iota(parent.begin(), parent.end(), 0);

        function<int(int)> find = [&](int x) {
            if (parent[x] != x) parent[x] = find(parent[x]);
            return parent[x];
        };

        auto unite = [&](int a, int b) {
            a = find(a);
            b = find(b);
            if (a == b) return;
            if (rank[a] < rank[b]) swap(a, b);
            parent[b] = a;
            if (rank[a] == rank[b]) ++rank[a];
        };

        vector<bool> ans;
        ans.reserve(requests.size());

        for (auto& req : requests) {
            int u = req[0], v = req[1];
            int ru = find(u), rv = find(v);

            if (ru == rv) {
                ans.push_back(true);
                continue;
            }

            bool ok = true;

            for (auto& r : restrictions) {
                int a = find(r[0]);
                int b = find(r[1]);

                if ((a == ru && b == rv) || (a == rv && b == ru)) {
                    ok = false;
                    break;
                }
            }

            if (ok) {
                unite(ru, rv);
                ans.push_back(true);
            } else {
                ans.push_back(false);
            }
        }

        return ans;
    }
};