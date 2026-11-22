class Solution {
public:
    vector<int>toposort(vector<vector<int>>&adj, vector<int>&indeg){
        int n = indeg.size();
        queue<int>q;
        for(int i=0; i<n; i++){
            if(indeg[i] == 0){
                q.push(i);
            }
        }

        vector<int>topo;
        while(!q.empty()){
            int curr = q.front();
            q.pop();
            topo.push_back(curr);

            for(int neigh: adj[curr]){
                indeg[neigh]--;
                if(indeg[neigh] == 0)
                    q.push(neigh);
            }
        }
        return topo;
    }

    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        // Assign group to loners
        for(int i=0; i<n; i++){
            if(group[i] == -1)
                group[i] = m++;
        }

        // make graph and indegree
        vector<vector<int>>itemGraph(n), groupGraph(m);
        vector<int>itemIndeg(n), groupIndeg(m);

        for(int i=0; i<n; i++){
            for(int &prev: beforeItems[i]){
                itemGraph[prev].push_back(i);
                itemIndeg[i]++;

                if(group[i] != group[prev]){
                    groupGraph[group[prev]].push_back(group[i]);
                    groupIndeg[group[i]]++;
                }
            }
        }

        vector<int>itemOrder = toposort(itemGraph, itemIndeg);
        vector<int>groupOrder = toposort(groupGraph, groupIndeg);

        vector<vector<int>>groupToItem(m);
        for(int item: itemOrder){
            groupToItem[group[item]].push_back(item);
        }

        vector<int>result;
        for(int grp: groupOrder){
            for(int item: groupToItem[grp]){
                result.push_back(item);
            }
        }
        return result.size() == n ? result : vector<int>();
    }

};