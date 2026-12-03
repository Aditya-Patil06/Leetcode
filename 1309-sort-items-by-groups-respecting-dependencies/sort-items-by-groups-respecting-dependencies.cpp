class Solution {
public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        // Assign each ungrouped item a unique group id.
        vector<int> grp = group;
        int G = m;
        for (int i = 0; i < n; ++i) {
            if (grp[i] == -1) {
                grp[i] = G++;
            }
        }

        // Item graph and group graph.
        vector<vector<int>> adjItem(n), adjGroup(G);
        vector<int> indegItem(n, 0), indegGroup(G, 0);

        for (int i = 0; i < n; ++i) {
            for (int before : beforeItems[i]) {
                // Dependency: before -> i
                adjItem[before].push_back(i);
                ++indegItem[i];

                // If they belong to different groups, add a group dependency.
                int gb = grp[before];
                int gi = grp[i];
                if (gb != gi) {
                    adjGroup[gb].push_back(gi);
                    ++indegGroup[gi];
                }
            }
        }

        // Topological sort of items.
        vector<int> itemOrder;
        itemOrder.reserve(n);

        queue<int> q;
        for (int i = 0; i < n; ++i) {
            if (indegItem[i] == 0) q.push(i);
        }

        while (!q.empty()) {
            int u = q.front();
            q.pop();
            itemOrder.push_back(u);

            for (int v : adjItem[u]) {
                if (--indegItem[v] == 0) {
                    q.push(v);
                }
            }
        }

        if ((int)itemOrder.size() != n) return {};

        // Topological sort of groups.
        vector<int> groupOrder;
        groupOrder.reserve(G);

        for (int g = 0; g < G; ++g) {
            if (indegGroup[g] == 0) q.push(g);
        }

        while (!q.empty()) {
            int g = q.front();
            q.pop();
            groupOrder.push_back(g);

            for (int h : adjGroup[g]) {
                if (--indegGroup[h] == 0) {
                    q.push(h);
                }
            }
        }

        if ((int)groupOrder.size() != G) return {};

        // Collect items per group in item-topological order.
        vector<vector<int>> itemsByGroup(G);
        for (int u : itemOrder) {
            itemsByGroup[grp[u]].push_back(u);
        }

        // Output groups in group-topological order.
        vector<int> ans;
        ans.reserve(n);

        for (int g : groupOrder) {
            for (int u : itemsByGroup[g]) {
                ans.push_back(u);
            }
        }

        return ans;
    }
};