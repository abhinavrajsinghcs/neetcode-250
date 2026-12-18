class Solution {
public:
    int islandPerimeter(vector<vector<int>>& grid) {
        int row = grid.size();
        int col = grid[0].size();

        int dx[4] = {-1,1,0,0};
        int dy[4] = {0,0,-1,1};
        int ans = 0;
        for(int i=0;i<row;++i){
            for(int j=0;j<col;++j){
                if(grid[i][j]==1){
                    for(int k=0;k<4;++k){
                        int ni = i + dx[k];
                        int nj = j + dy[k];
                        if(ni<0 || nj < 0 || ni >= row || nj >= col || grid[ni][nj]==0) ans++;
                    }
                }
            }
        }
    return ans;
    }
};