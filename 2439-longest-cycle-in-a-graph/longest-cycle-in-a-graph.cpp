
class Solution {
public:
    int ans = -1;

    void dfs(int curr, vector<int>& edges,
             vector<int>& pos, vector<int>& vis,
             vector<int>& path, int len)
    {
        vis[curr] = 1;
        pos[curr] = len;
        path.push_back(curr);

        int it = edges[curr];

        if(it == -1)
            return;

        if(vis[it])
        {
            if(pos[it] != -1)
            {
                ans = max(ans, len + 1 - pos[it]);
            }
            return;
        }

        dfs(it, edges, pos, vis, path, len + 1);
    }

    int longestCycle(vector<int>& edges) {
        int n = edges.size();

        vector<int> vis(n, 0);
        vector<int> pos(n, -1);

        for(int i = 0; i < n; i++)
        {
            if(!vis[i])
            {
                vector<int> path;

                dfs(i, edges, pos, vis, path, 0);

                for(int node : path)
                    pos[node] = -1;
            }
        }

        return ans;
    }
};
