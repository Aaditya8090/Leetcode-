class Solution {
public:
    long long ans = 0; int seat;
    pair<long long, long long>dfs(int src, int par, vector<vector<int>>&adj){
        long long people = 1;
        long long car = 0;

        for(int neigh: adj[src]){
            if(neigh == par)continue;
            auto tmp = dfs(neigh, src, adj);
            people += tmp.first;
            car += tmp.second;
        }

        ans += car;

        return {people, (people+seat-1)/seat};
    }

    long long minimumFuelCost(vector<vector<int>>& roads, int seats) {
        int n = roads.size()+1;
        seat = seats;

        vector<vector<int>>adj(n);
        for(auto &e: roads){
            adj[e[0]].push_back(e[1]);
            adj[e[1]].push_back(e[0]);
        }
        dfs(0, -1, adj);
        return ans;
    }
};