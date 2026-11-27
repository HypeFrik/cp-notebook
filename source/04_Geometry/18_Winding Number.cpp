int pointInPolygon(Point pt, Polygon a) { // O(N)
  int n = a.p.size(), winding_number = 0;
  for (int i = 0; i < n; i++) {
    if (pt == a.p[i]) return 0;
    int j = (i + 1) % n;
    if (equal(a.p[i].y, pt.y) && equal(a.p[j].y, pt.y)) {
      if (between(pt.x, a.p[i].x, a.p[j].x)) return 0;
    } else {
      bool below = less(a.p[i].y, pt.y);
      if (below != less(a.p[j].y, pt.y)) {
        int o = orientation(pt, a.p[j], a.p[i]);
        if (o == 0) return 0;
        if (below == (o > 0)) winding_number += below ? 1 : -1;
      }
    }
  }
  return winding_number == 0 ? 1 : -1;
}
