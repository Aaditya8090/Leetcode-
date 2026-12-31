class Solution {
public:
    int findCenter(vector<vector<int>>& edges) {
        int n = edges.size();
        
        vector<int>out(n+2);  
        for(auto &ed: edges){
            out[ed[0]]++;
            out[ed[1]]++;
        } 

        for(int i=1; i<=n+1; i++){
            if(out[i]>1)
                return i;
        }
        return -1;
    }
};