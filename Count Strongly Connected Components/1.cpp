class Solution {
  public:
    void kosaraju(int node, vector<vector<int>> &adj, vector<bool> &visited,
                  stack<int> &s) {
      visited[node] = 1;
      for (int j = 0; j < adj[node].size(); j++) {
        if (!visited[adj[node][j]])
          kosaraju(adj[node][j], adj, visited, s);
      }
      s.push(node);
    }
    void dfs(int node, vector<vector<int>> &adj, vector<bool> &visited) {
      visited[node] = 1;
      for (int j = 0; j < adj[node].size(); j++) {
        if (!visited[adj[node][j]])
          dfs(adj[node][j], adj, visited);
      }
    }
    int countSCC(vector<vector<int>> &adj) {
      // code here
      int V = adj.size();
      vector<bool> visited(V, 0);
      stack<int> s;
      for (int i = 0; i < V; i++) {
        if (!visited[i])
          kosaraju(i, adj, visited, s);
      }
      vector<vector<int>> adj2(V);

      for (int i = 0; i < V; i++) {
        for (int j = 0; j < adj[i].size(); j++) {
          int u = i;
          int v = adj[i][j];
          adj2[v].push_back(i);
        }
      }
      for (int i = 0; i < V; i++)
        visited[i] = 0;
      int ans = 0;
      while (!s.empty()) {

        int i = s.top();
        s.pop();
        if (!visited[i]) {
          dfs(i, adj2, visited);
          ans++;
        }
      }
      return ans;
    }
};