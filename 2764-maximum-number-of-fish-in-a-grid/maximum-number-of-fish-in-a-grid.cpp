class Solution {
public:
    vector<pair<int, int>>d;
    int sum=0, n, m;

    bool isVal(int r, int c, int n, int m){
        if(r<0 || r>=n || c<0 || c>=m)
            return false;
        return true;
    }

    void dfs(int r, int c, vector<vector<int>>& grid){
        sum += grid[r][c];
        grid[r][c] = 0;


        for(auto &[dr, dc]: d){
            int nr = r+dr;
            int nc = c+dc;
            if(isVal(nr, nc, n, m) && grid[nr][nc]>0)
                dfs(nr, nc, grid);
        }
    }

    int findMaxFish(vector<vector<int>>& grid) {
        d = {{0,-1}, {0, 1}, {-1, 0}, {1, 0}};

        n = grid.size();
        m = grid[0].size();

        int ans = 0;
        for(int i=0; i<n; i++){
            for(int j=0; j<m; j++){
                if(grid[i][j]>0){
                    dfs(i, j, grid);
                    ans = max(ans, sum);
                    sum = 0;
                }
            }
        }
        return ans;
    }
};