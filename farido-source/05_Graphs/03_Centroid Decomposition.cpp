int find_size(int cur, int prev) {
  if(vis[cur]) return 0;
  sz[cur] = 1;
  for(auto &nxt : adj[cur]) {
    if(nxt == prev) continue;
    sz[cur] += find_size(nxt, cur);
  }
  return sz[cur];
}

int find_centroid(int nw) {
  int siz = find_size(nw, -1) / 2;
  bool found = false;
  while(!found) {
    found = true;
    for(auto i : adj[nw]) {
      if(!vis[i] && sz[i] < sz[nw]) {
        if(sz[i] > siz) {
          found = false;
          nw = i;
          break;
        }
      }
    }
  }
  vis[nw] = true;
  for(int i : adj[nw]) {
    if(!vis[i]) par_c[find_centroid(i)] = nw;
  }
  return nw;
}