struct TarjanTree {
  int n, timer = 0, edge_id = 0;
  vector<vector<pair<int,int>>> adj;
  vector<int> disc, low, child, stk;

  vector<bool> bridge; int brt_sz; vector<int> brt_id;
  vector<vector<int>> bct_components, bct_adj;

  vector<bool> articulation; int bct_sz;
  vector<vector<int>> brt_components, brt_adj;

  TarjanTree(int n) : n(n), adj(n+1), disc(n+1, -1), low(n+1, 1), child(n+1) {}

  void addEdge(int u, int v) {
    adj[u].emplace_back(v, edge_id);
    adj[v].emplace_back(u, edge_id);
    edge_id++;
  }

  void dfs(int cur, int prv_edge = -1) { // O(V + E)
    disc[cur] = low[cur] = timer++; stk.push_back(cur);
    for (auto [nxt, e] : adj[cur]) {
      if (disc[nxt] == -1) {
        child[cur]++;
        dfs(nxt, e);
        low[cur] = min(low[cur], low[nxt]);
        if (low[nxt] > disc[cur]) bridge[e] = true;
        if (low[nxt] >= disc[cur]) {
          if (prv_edge != -1) articulation[cur] = true;
          bct_components.push_back({cur});
          vector<int> &ccomp = bct_components.back();
          while (ccomp.back() != nxt) {
            ccomp.push_back(stk.back());
            stk.pop_back();
          }
        }
      } else if (e != prv_edge) {
          ow[cur] = min(low[cur], disc[nxt]);
      }
    }
    if (prv_edge == -1) {
      articulation[cur] = (child[cur] != 1);
      if (child[cur] == 0) bct_components.push_back({cur});
    }
  }

  void bridgeDfs(int cur, int comp) {
    brt_id[cur] = comp;
    for (auto [nxt, e] : adj[cur]) {
      if (bridge[e] || brt_id[nxt] != -1) continue;
      bridgeDfs(nxt, comp);
    }
  }

  void build() { // O(V + E log E)
    bridge.assign(edge_id + 1, false);
    articulation.assign(n + 1, false);
    for (int i = 1; i <= n; i++) if (disc[i] == -1) dfs(i);

    brt_sz = 0;
    brt_id.assign(n + 1, -1);
    for (int i = 1; i <= n; i++) {
      if (brt_id[i] == -1) bridgeDfs(i, brt_sz++);
    }
    brt_components.assign(brt_sz, {});
    for (int i = 1; i <= n; i++) brt_components[brt_id[i]].push_back(i);

    brt_adj.assign(brt_sz, {});
    for (int i = 1; i <= n; i++) {
      for (auto [nxt, e] : adj[i]) {
        if (brt_id[i] == brt_id[nxt]) continue;
        brt_adj[brt_id[i]].push_back(brt_id[nxt]);
      }
    }
    for (auto &v : brt_adj) {
      sort(v.begin(), v.end());
      v.erase(unique(v.begin(), v.end()), v.end());
    }

    bct_sz = n;
    bct_adj.assign(n + 1, {});
    for (auto ccomp : bct_components) {
      bct_sz++;
      bct_adj.push_back(ccomp);
      for (auto cur : ccomp) bct_adj[cur].push_back(bct_sz);
    }
  }
};
