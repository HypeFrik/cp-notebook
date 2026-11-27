// halfplanes to the LEFT of vector pq
struct Halfplane {
  Point p, pq;
  ld angle;
  Halfplane() {}
  Halfplane(const Point &a, const Point &b) : p(a), pq(b - a) {
    angle = atan2l(pq.y, pq.x);
  }
  bool out(const Point &r) { return (pq * (r - p)) < -EPS; }
  bool operator <( const Halfplane &e) const { return angle < e.angle; }
  friend Point isect(const Halfplane &s, const Halfplane &t) {
    ld alpha = ((t.p - s.p) * t.pq) / (s.pq * t.pq);
    return s.p + (s.pq * alpha);
  }
};

vector<Point> hpIntersect(vector<Halfplane> &H, ld bx, ld by) { // O(NlogN)
  Point box[4] = {Point(bx, by), Point(0, by), Point(0, 0), Point(bx, 0)};
  for (int i = 0; i < 4; i++) {
    Halfplane aux(box[i], box[(i+1) % 4]);
    H.push_back(aux);
  }
  sort(H.begin(), H.end());
  deque<Halfplane> dq; int len = 0;
  for (int i = 0; i < (int)H.size(); i++) {
    while (len > 1 && H[i].out(isect(dq[len-1], dq[len-2]))) {
      dq.pop_back(); len--;
    }
    while (len > 1 && H[i].out(isect(dq[0], dq[1]))) {
      dq.pop_front(); len--;
    }
    if (len > 0 && fabsl(H[i].pq * dq[len-1].pq) < EPS) {
      if ((H[i].pq | dq[len-1].pq) < 0.0) return vector<Point>();
      if (H[i].out(dq[len-1].p)) {
        dq.pop_back();
        len--;
      } else continue;
    }
    dq.push_back(H[i]); len++;
  }
  while (len > 2 && dq[0].out(isect(dq[len-1], dq[len-2]))) {
    dq.pop_back(); len--;
  }
  while (len > 2 && dq[len-1].out(isect(dq[0], dq[1]))) {
    dq.pop_front(); len--;
  }
  if (len < 3) return vector<Point>();
  vector<Point> ret(len);
  for (int i = 0; i + 1 < len; i++) {
    ret[i] = isect(dq[i], dq[i+1]);
  }
  ret.back() = isect(dq[len-1], dq[0]);
  return ret;
}
