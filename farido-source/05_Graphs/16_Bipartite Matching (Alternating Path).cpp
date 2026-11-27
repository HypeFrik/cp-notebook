// Link:
// https://tlx.toki.id/problems/inc-2018/F/submissions/737150
int match[MAX];
bool vis[MAX];
vi v[MAX];
int aug(int l) {
  if(vis[l]) return 0;
  vis[l] = 1;
  for(auto r : v[l]) if(match[r] == -1
                          || aug(match[r])) {
      match[r] = l;
      return 1;
    }
  return 0;
} // do not forget to reset vis[]

rep(i, 1, n)mems(vis, 0), ans += aug(i);
