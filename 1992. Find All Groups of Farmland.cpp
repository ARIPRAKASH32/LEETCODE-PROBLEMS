class Solution {
private:
    void check(int i, int j,
               vector<vector<bool>>& visited,
               vector<vector<int>>& land,
               int& maxRow, int& maxCol) {

        int n = land.size();
        int m = land[0].size();

        // Check boundaries
        if (i < 0 || i >= n || j < 0 || j >= m) {
            return;
        }

        // Already visited or forest
        if (visited[i][j] || land[i][j] == 0) {
            return;
        }

        // Mark current cell as visited
        visited[i][j] = true;

        // Update bottom-right coordinates
        maxRow = max(maxRow, i);
        maxCol = max(maxCol, j);

        // Explore all four directions
        check(i + 1, j, visited, land, maxRow, maxCol);
        check(i - 1, j, visited, land, maxRow, maxCol);
        check(i, j + 1, visited, land, maxRow, maxCol);
        check(i, j - 1, visited, land, maxRow, maxCol);
    }

public:
    vector<vector<int>> findFarmland(vector<vector<int>>& land) {

        int n = land.size();
        int m = land[0].size();

        vector<vector<int>> ans;

        vector<vector<bool>> visited(n, vector<bool>(m, false));

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {

                if (land[i][j] == 1 && !visited[i][j]) {

                    int maxRow = i;
                    int maxCol = j;

                    check(i, j, visited, land, maxRow, maxCol);

                    ans.push_back({i, j, maxRow, maxCol});
                }
            }
        }

        return ans;
    }
};
