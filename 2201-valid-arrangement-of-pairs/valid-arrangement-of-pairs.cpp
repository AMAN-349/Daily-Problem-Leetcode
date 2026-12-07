class Solution {
public:
    void dfs(int node, unordered_map<int, vector<int>>& adj,
             unordered_map<int, int>& idx, vector<int>& ans)
    {
        while(idx[node] < adj[node].size())
        {
            int temp = adj[node][idx[node]++];
            dfs(temp, adj, idx, ans);
        }
        ans.push_back(node);
    }

    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        unordered_map<int, vector<int>> adj;
        unordered_map<int,int> indegree, outdegree;

        for(auto &i : pairs) {
            int u = i[0], v = i[1];
            adj[u].push_back(v);
            outdegree[u]++;
            indegree[v]++;
        }

        int start = pairs[0][0];

        for(auto &it : outdegree) {
            int node = it.first;
            if(outdegree[node] == indegree[node] + 1) {
                start = node;
                break;
            }
        }

        vector<int> ans;
        ans.reserve(pairs.size() + 1);

        unordered_map<int,int> idx;
        dfs(start, adj, idx, ans);

        reverse(ans.begin(), ans.end());

        vector<vector<int>> res;
        res.reserve(pairs.size());

        for(int i = 0; i + 1 < ans.size(); i++)
            res.push_back({ans[i], ans[i+1]});

        return res;
    }
};