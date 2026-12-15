class Solution {
public:
    int m, n;

    void dfs(vector<vector<int>>& land, int i, int j,
             int& bottom, int& right) {

        if (i < 0 || j < 0 || i >= m || j >= n || land[i][j] == 0)
            return;

        land[i][j] = 0;

        bottom = max(bottom, i);
        right = max(right, j);

        dfs(land, i + 1, j, bottom, right);
        dfs(land, i - 1, j, bottom, right);
        dfs(land, i, j + 1, bottom, right);
        dfs(land, i, j - 1, bottom, right);
    }

    vector<vector<int>> findFarmland(vector<vector<int>>& land) {
        m = land.size();
        n = land[0].size();

        vector<vector<int>> ans;

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {

                if (land[i][j] == 1) {
                    int bottom = i;
                    int right = j;

                    dfs(land, i, j, bottom, right);

                    ans.push_back({i, j, bottom, right});
                }
            }
        }

        return ans;
    }
};