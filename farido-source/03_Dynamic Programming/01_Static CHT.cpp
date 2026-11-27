struct Line {
  ll m, c;
  Line(ll m, ll c) : m(m), c(c) {}
  ll operator()(ll x) {
    return m * x + c;
  }
};
bool checkIntersection(Line A, Line B, Line C) {
  lll num1 = A.c - B.c, den1 = B.m - A.m;
  if(den1 < 0) {
    num1 *= -1;
    den1 *= -1;
  }
  lll num2 = B.c - C.c, den2 = C.m - B.m;
  if(den2 < 0) {
    num2 *= -1;
    den2 *= -1;
  }
  return (num1 * den2) <= (num2 * den1);
}
bool checkIntersection(Line A, Line B, lll x) {
  lll num = A.c - B.c, den = B.m - A.m;
  if(den < 0) {
    num *= -1;
    den *= -1;
  }
  return (num < (x * den));
}

struct CHT {
  vector<Line> hull;

  void insertLine(Line L) {
    while(hull.size() >= 2) {
      if(L.m == hull.back().m) {
        L.c = max(L.c, hull.back().c);
        hull.pop_back();
      } else if(checkIntersection(L, hull.end()[-1],
                                  hull.end()[-2]))
        hull.pop_back();
      else break;
    }
    hull.push_back(L);
  }

  ll getOpt(ll x) {
    ll l = 1, r = hull.size() - 1, ans = 0;
    // line whose intersection with the previous line is <= x
    while(l <= r) {
      ll mid = (l + r) >> 1;
      if(checkIntersection(hull[mid], hull[mid - 1],
                           x)) {
        ans = mid;
        l = mid + 1;
      } else
        r = mid - 1;
    }
    return hull[ans](x);
  }
};