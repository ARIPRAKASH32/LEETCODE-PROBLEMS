constexpr int N=1e3+2;
int dp[2][N];
class Solution {
public:
    int cnt=0;
    void f(vector<vector<int>>& grid, int row, int col, bool vor){
        memset(dp[0], 0, (col+2)*sizeof(int));
        memset(dp[1], 0, (col+2)*sizeof(int));
        int i0=(-(vor==1) & row-1), step=1-(vor==1)*2, iN=(-(vor==0) & row-1)+step;
        for(int i=i0; i!=iN; i+=step){
            bool cur=i&1, prv=!cur;
            for(int j=0; j<col; j++){
                const bool is1=grid[i][j]==1;
                dp[cur][j+1]=(-is1 & 1+min(dp[prv][j+1], min(dp[prv][j], dp[prv][j+2])));
                cnt+=(-is1 & dp[cur][j+1]-1);
            }
        }
    }
    int countPyramids(vector<vector<int>>& grid) {
        const int row=grid.size(), col=grid[0].size();
        f(grid, row, col, 1);
        f(grid, row, col, 0);
        return cnt;
    }
};
