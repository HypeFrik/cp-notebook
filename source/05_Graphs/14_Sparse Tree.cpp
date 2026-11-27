// O(K log K + K*qLCA)
struct SparseTree {
  // Details omitted for conciseness

  SparseTree() {}
  void build() {
    // Remove parent from adjacency list
    // Build LCA (preferably with sparse table)
  }

  ll calculate(vector<ll>& P) {
    vector<pll> Q, Qlca;
    for(auto i : P) {
      Q.push_back({tin[i], i});
    }
    sort(Q.begin(), Q.end());
    Qlca = {Q[0]};
    sparseNodes.clear();
    for(ll i = 1; i < Q.size(); i++) {
      ll c = LCA(Q[i - 1].se, Q[i].se);
      Qlca.push_back({tin[c], c});
      Qlca.push_back(Q[i]);
    }
    sort(Qlca.begin(), Qlca.end());
    Qlca.erase(unique(Qlca.begin(), Qlca.end()), Qlca.end());
    for(auto i : Qlca)
      sparseNodes.push_back(i.se);
    for(auto s : sparseNodes)
      sparseChild[s].clear();
    vector<ll> st;
    for(auto &[t, u] : Qlca) {
      while(!st.empty()) {
        if(!isAncestor(st.back(), u))
          st.pop_back();
        else {
          sparseChild[st.back()].push_back({
            u, depth[u] - depth[st.back()]});
          parentEdge[u] = {st.back(),
                           depth[u] - depth[st.back()]};
          break;
        }
      }
      st.push_back(u);
    }
    // do stuff with the sparse tree here...
    return 0;
  }
};
