class Solution {
public:
    int ans=INT_MIN;
    vector<int>arr;
    bool bob(int src, int par, int time, vector<vector<int>>&adj){
        if(src == 0){
            arr[src] = time;
            return true;
        }

        for(int neigh: adj[src]){
            if(neigh == par)continue;
            bool tmp = bob(neigh, src, time+1, adj);
            if(tmp){
                arr[src] = time;
                return tmp;
            }
        }
        return false;
    }

    void alice(int src, int par, int tim, int sum, vector<vector<int>>&adj, vector<int>&am){
        if(arr[src] != -1){
            if(tim < arr[src]){
                sum += am[src];
            }else if(tim == arr[src]){
                sum += am[src]/2;
            }
        }else{
            sum += am[src];
        }

        int child=0;
        for(int neigh: adj[src]){
            if(neigh == par)continue;
            alice(neigh, src, tim+1, sum, adj, am);
            child++;
        }
        if(child == 0)
            ans = max(ans, sum);
    }

    int mostProfitablePath(vector<vector<int>>& edges, int bobb, vector<int>& amount) {
        int n = edges.size()+1;
        arr.resize(n, -1);

        vector<vector<int>>adj(n);
        for(auto &e: edges){
            adj[e[0]].push_back(e[1]);
            adj[e[1]].push_back(e[0]);
        }

        bob(bobb, -1, 0, adj);
        alice(0, -1, 0, 0, adj, amount);
        return ans;
    }
};