class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        int m = pairs.size();

        // adjacency: node -> list of edge indices
        unordered_map<int, vector<int>> adj;
        unordered_map<int, int> indeg, outdeg;

        for (int i = 0; i < m; ++i) {
            int u = pairs[i][0], v = pairs[i][1];
            adj[u].push_back(i);
            ++outdeg[u];
            ++indeg[v];
        }

        // Find the start node of the Eulerian trail.
        // If every node has equal in/out degree, any node with outgoing edges works.
        int start = pairs[0][0];
        for (auto& [node, out] : outdeg) {
            if (out - indeg[node] == 1) {
                start = node;
                break;
            }
        }

        // Iterative Hierholzer's algorithm
        vector<int> st;
        st.reserve(m + 1);
        st.push_back(start);

        vector<int> path;
        path.reserve(m + 1);

        while (!st.empty()) {
            int u = st.back();

            auto it = adj.find(u);
            if (it != adj.end() && !it->second.empty()) {
                int edgeIdx = it->second.back();
                it->second.pop_back();

                int v = pairs[edgeIdx][1];
                st.push_back(v);
            } else {
                path.push_back(u);
                st.pop_back();
            }
        }

        reverse(path.begin(), path.end());

        // Convert the node path back into pairs.
        vector<vector<int>> ans;
        ans.reserve(m);

        for (int i = 0; i < m; ++i) {
            ans.push_back({path[i], path[i + 1]});
        }

        return ans;
    }
};