struct Point {
  ll x, y;
  Point() {}
  Point(ll x, ll y) : x(x), y(y) {}
};
using ppp    = pair<Point, Point>;
#define sqr(x)  ((x)*(x))
inline bool compX(const Point& A,
                  const Point& B) {
  return (A.x < B.x || (A.x == B.x && A.y < B.y));
}
inline bool compY(const Point& A,
                  const Point& B) {
  return (A.y < B.y || (A.y == B.y && A.x < B.x));
}

pair<ll, ppp> closest(vector<Point>& V) {
  ll ret = 9e18;
  ppp bct;
  int n = V.size(), sgp = 1;
  Point strip[n], tmp[n];
  pair<pii, ll> seg[2 * n + 5];
  seg[0] = {{0, n}, 0};
  sort(all(V), compX);
  for(int c = 0; c < sgp;) {
    for(int d = sgp; c < d; c++) {
      auto [p, mx] = seg[c];
      auto [l, r] = p;
      int m = (l + r) >> 1;
      seg[c].se = V[m].x;
      if(m - l > 1) seg[sgp++] = {{l, m}, 0};
      if(r - m > 1) seg[sgp++] = {{m, r}, 0};
    }
  }
  for(int i = sgp - 1; i >= 0; i--) {
    auto &[l, r] = seg[i].fi;
    ll mx = seg[i].se;
    int m = (l + r) >> 1, ssz = 0;
    for(int pl = l, pr = m, pt = l; pl < m
        || pr < r;) {
      if(pl == m)
        swap(tmp[pt++], V[pr++]);
      else if(pr == r || compY(V[pl], V[pr]))
        swap(tmp[pt++], V[pl++]);
      else
        swap(tmp[pt++], V[pr++]);
    }
    for(int i = l; i < r; i++) {
      swap(tmp[i], V[i]);
      if(sqr(V[i].x - mx) < ret) strip[ssz++] = V[i];
    }
    for(int pl = 0, pr = 0; pr < ssz; pr++) {
      for(int pr = pl + 1, j = 1; pr < ssz
          && j <= 6; pr++, j++) {
        ll cur = sqr(strip[pl].x - strip[pr].x) +
                 sqr(strip[pl].y - strip[pr].y);
        if(cur < ret) {
          ret = cur;
          bct = {strip[pl], strip[pr]};
        }
      }
    }
  }
  return {ret, bct};
}
