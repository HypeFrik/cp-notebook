// graph 1-based index
struct HLD {
  vector<vector<int>> adj;
  vector<int> sz, tin, tout, root, parent;
  Segtree DS;
  int timer = -1;

  void dfs(int cur, int par) {
    sz[cur] = 1;
    parent[cur] = par;
    for(auto &v : adj[cur]) if(v != par) {
        dfs(v, cur);
        sz[cur] += sz[v];
        if(sz[v] > sz[adj[cur][0]]) swap(v, adj[cur][0]);
      }
  }

  void chain(int cur, int par) {
    if(par == cur) root[cur] = cur;
    tin[cur] = ++timer;
    for(auto& v : adj[cur]) if(v != par) {
        root[v] = (v == adj[cur][0] ? root[cur] : v);
        chain(v, cur);
      }
    tout[cur] = timer;
  }

  bool is_ancestor(int anc, int dec) {
    return tin[anc] <= tin[dec]
           && tout[dec] <= tout[anc];
  }

  HLD(int n) :
    adj(n + 1),
    sz(n + 1), tin(n + 1), tout(n + 1), root(n + 1),
    parent(n + 1, -1)
  {}

  void add_edge(int u, int v) {
    adj[u].push_back(v);
    adj[v].push_back(u);
  }

  void update_path(int u, int v, int x) {
    for(; tin[root[u]] != tin[root[v]];
        v = parent[root[v]]) {
      if(tin[u] > tin[v]) swap(u, v);
      DS.update(tin[root[v]], tin[v], x);
    }
    if(tin[u] > tin[v]) swap(u, v);
    DS.update(tin[u], tin[v], x);
  }

  int query_path(int u, int v) {
    int ans = -1;
    for(; tin[root[u]] != tin[root[v]];
        v = parent[root[v]]) {
      if(tin[u] > tin[v]) swap(u, v);
      ans = max(ans, DS.query(tin[root[v]], tin[v]));
    }
    if(tin[u] > tin[v]) swap(u, v);
    ans = max(ans, DS.query(tin[u], tin[v]));
    return ans;
  }

  int query_path_edge_values(int u, int v) {
    int ans = -1;
    for(; tin[root[u]] != tin[root[v]];
        v = parent[root[v]]) {
      if(tin[u] > tin[v]) swap(u, v);
      if(is_ancestor(root[v], u))
        ans = max(ans, DS.query(tin[root[v]] + 1,
                                tin[v]));
      else
        ans = max(ans, DS.query(tin[root[v]], tin[v]));
    }
    if(tin[u] > tin[v]) swap(u, v);
    if(is_ancestor(u, v)) ans = max(ans,
                                      DS.query(tin[u] + 1, tin[v]));
    else ans = max(ans, DS.query(tin[u], tin[v]));
    return ans;
  }

  void update_subtree(int u, int x) {
    DS.update(tin[u], tout[u], x);
  }
  int query_subtree(int u) {
    return DS.query(tin[u], tout[u]);
  }

  void init() {
    dfs(1, 1);
    chain(1, 1);
    DS.init(timer + 1);
  }
};
