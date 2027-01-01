class Solution {
public:
    int networkDelayTime(vector<vector<int>>& times, int n, int k) {
        vector<vector<pair<int, int>>>adj(n+1);
        for(auto t: times){
            adj[t[0]].push_back({t[1], t[2]});
        }

        priority_queue<pair<int, int> , vector<pair<int, int>>, greater<pair<int, int>>>pq;
        vector<int>dist(n+1, INT_MAX);

        dist[k] = 0;
        pq.push({0, k});

        while(!pq.empty()){
            auto [currDist, node] = pq.top();
            pq.pop();

            if(currDist > dist[node])
                continue;

            for(auto [neigh, d]: adj[node]){
                if(currDist + d < dist[neigh]){
                    dist[neigh] = currDist+d;
                    pq.push({dist[neigh], neigh});
                }
            }
        }

        int ans = -1;
        for(int i=1; i<=n; i++){
            if(dist[i] == INT_MAX)
                return -1;
            // if(i!=k)
                ans = max(ans, dist[i]);
        }
        return ans;
    }
};