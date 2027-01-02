class Solution {
public:
    vector<int> curr;
    vector<int> ans;

    int dfs1(int src, int par, vector<int>& good, vector<vector<int>>& adj) {
        int tmp = good[src] ? 1 : -1;

        for (int neigh : adj[src]) {
            if (neigh == par)
                continue;
            int child = dfs1(neigh, src, good, adj);
            tmp += child > 0 ? child : 0;
        }
        return curr[src] = tmp;
    }

    void dfs2(int src, int par, int par_ans, vector<int>& good,
              vector<vector<int>>& adj) {
        if (curr[src] < 0) {
            ans[src] = curr[src] + par_ans;
            ans[src] = max(curr[src], ans[src]);
        } else {
            ans[src] = max(curr[src], par_ans);
        }

        for (int neigh : adj[src]) {
            if (neigh == par)
                continue;
            dfs2(neigh, src, ans[src], good, adj);
        }
    }

    vector<int> maxSubgraphScore(int n, vector<vector<int>>& edges,
                                 vector<int>& good) {
        vector<vector<int>> adj(n);
        for (auto& e : edges) {
            adj[e[0]].push_back(e[1]);
            adj[e[1]].push_back(e[0]);
        }

        curr.resize(n);
        ans.resize(n);

        dfs1(0, -1, good, adj);
        dfs2(0, -1, curr[0], good, adj);
        return ans;
    }
};