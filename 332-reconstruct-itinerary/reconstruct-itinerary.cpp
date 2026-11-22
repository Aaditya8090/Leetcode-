class Solution {
public:
    vector<string>path;
    int numOfTickets;
    void dfs(const string& fromAir, unordered_map<string, vector<string>>& adj) {
        auto& neighbors = adj[fromAir];
        while (!neighbors.empty()) {
            string toAir = neighbors.back();
            neighbors.pop_back(); // O(1) removal
            dfs(toAir, adj);
        }
        // Push airport after all its outgoing flights are exhausted
        path.push_back(fromAir);
    }

    vector<string> findItinerary(vector<vector<string>>& tickets) {
        numOfTickets = tickets.size();

        unordered_map<string, vector<string>>adj;
        for(auto &tic: tickets){
            adj[tic[0]].push_back(tic[1]);
        }

        for(auto &[a, b]: adj){
            sort(b.rbegin(), b.rend());
        }

        dfs("JFK", adj);
        reverse(path.begin(), path.end());
        return path;
    }
};