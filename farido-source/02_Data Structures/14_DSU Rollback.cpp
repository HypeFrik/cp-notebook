struct DSU {
  vector<int>p, sz, hist;
  int CC;

  DSU() {}
  DSU(int N) {
    p.assign(N + 2, 0);
    sz.assign(N + 2, 1);
    iota(p.begin(), p.end(), 0);
    CC = N;
  }

  int par(int x) {
    return ((p[x] == x) ? (x) : (par(p[x])));
  }

  void join(int a, int b) {
    a = par(a);
    b = par(b);
    if(a == b) return;
    if(sz[a] < sz[b]) swap(a, b);
    hist.emplace_back(b);
    sz[a] += sz[b];
    p[b] = a;
    CC--;
  }

  void save() {
    hist.emplace_back(-1);
  }

  void rollback() {
    while(!hist.empty()) {
      int x = hist.back();
      hist.pop_back();
      if(x == -1) return;
      sz[p[x]] -= sz[x];
      p[x] = x;
      CC++;
    }
  }
};

struct QueryTree {
  vector<vector<pii>>q;
  vector<int>ans;
  DSU dsu;
  int N, T;

  QueryTree(int _N, int _T): N(_N), T(_T) {
    q.assign(4 * T + 2, vector<pii>());
    ans.assign(T + 2, - 1);
    dsu = DSU(N);
  }

  void update(int l, int r, int idx, int from,
              int to, int u, int v) {
    if(l > to || r < from) return;
    if(from <= l && r <= to) {
      q[idx].emplace_back(u, v);
      return;
    }
    int mid = (l + r) / 2;
    update(l, mid, lc, from, to, u, v);
    update(mid + 1, r, rc, from, to, u, v);
  }

  void update(int from, int to, int u, int v) {
    update(1, T, 1, from, to, u, v);
  }

  void dfs(int l, int r, int idx) {
    dsu.save();
    for(auto &[u, v] : q[idx]) dsu.join(u, v);
    if(l == r) {
      ans[l] = dsu.CC;
      dsu.rollback();
      return;
    }
    int mid = (l + r) / 2;
    dfs(l, mid, lc);
    dfs(mid + 1, r, rc);
    dsu.rollback();
  }
};

int main() {
  int N, M;
  cin >> N >> M;
  map<pii, int>mp;
  QueryTree QT(N, M);
  vector<bool>ask(M + 2);
  for(int i = 1; i <= M; i++) {
    char c;
    cin >> c;
    if(c == '?')
      ask[i] = true;
    else {
      int u, v;
      cin >> u >> v;
      if(u > v) swap(u, v);
      if(c == '+') {
        mp[ {u, v}] = i;
      } else {
        QT.update(mp[ {u, v}], i, u, v);
        mp[ {u, v}] = -1;
      }
    }
  }
  for(auto &[x, v] : mp) {
    if(v == -1) continue;
    QT.update(v, M, x.first, x.second);
  }
  QT.dfs(1, M, 1);
  for(int i = 1; i <= M; i++)
    if(ask[i]) cout << QT.ans[i] << '\n';
  return 0;
}