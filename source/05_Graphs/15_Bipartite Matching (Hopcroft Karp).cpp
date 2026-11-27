const int N = ..., NIL = ..., INF = ...;
int matchU[2 * N], matchV[2 * N];
int dist[2 * N];

bool bfs() {
  queue<int> q;
  rep(i, 1, n) {
    if(matchU[i] == NIL) {
      dist[i] = 0;
      q.push(i);
    } else
      dist[i] = INF;
  }
  dist[NIL] = INF;
  while(!q.empty()) {
    int u = q.front();
    q.pop();
    if(dist[u] < dist[NIL]) {
      for(int v : adj[u]) {
        if(dist[matchV[v]] == INF) {
          dist[matchV[v]] = dist[u] + 1;
          q.push(matchV[v]);
        }
      }
    }
  }
  return dist[NIL] != INF;
}

int dfs(int u) {
  if(u == NIL) return 1;
  for(int v : adj[u]) {
    if(dist[matchV[v]] == dist[u] + 1 && dfs(matchV[v])) {
      matchV[v] = u;
      matchU[u] = v;
      return 1;
    }
  }
  dist[u] = INF;
  return 0;
}
// E sqrt V
int mcbm() {
  int ret = 0;
  rep(i, 1, n) matchU[i] = NIL;
  rep(i, n + 1, 2 * n) matchV[i] = NIL;
  while(bfs()) {
    rep(i, 1, n) if(matchU[i] == NIL)
      ret += dfs(i);
  }
  return ret;
}
