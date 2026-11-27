void make(arll(2) a, arll(2) b, arll(3) &line) {
  ll dx, dy, c;
  // y = (dy/dx) * x + c
  // dx * y = dy * x + c1
  dx = a[0] - b[0];
  dy = a[1] - b[1];
  c = dx * a[1] - dy * a[0];
  line = {dx, dy, c};
  return;
}

pair<double, double> segmentIntersection() {
  arll(3) l1, l2;
  arll(2) p1, p2, p3, p4;
  double px, py;
  cin >> p1[0] >> p1[1];
  cin >> p2[0] >> p2[1];
  make(p1, p2, l1);
  cin >> p3[0] >> p3[1];
  cin >> p4[0] >> p4[1];
  make(p3, p4, l2);
  // dy1 * y = dx1 * x + c1
  // dy2 * y = dx2 * x + c2
  // y = y
  // (dx1 * x + c1) * dy2 = (dx2 * x + c2) * dy1
  // (dx1*dy2 - dx2*dy1) x = c2*dy1 - c1*dy2
  px = (double)(l2[2] * l1[0] - l1[2] * l2[0]) /
       (l1[1] * l2[0] - l2[1] * l1[0]);
  // Asumsi segment tidak sejajar
  // y = (dx1 * px + c1) / dy1
  if(l1[0] == 0)
    py = (double)(l2[1] * px + l2[2]) / l2[0];
  else
    py = (double)(l1[1] * px + l1[2]) / l1[0];
  if(p1[0] > p2[0])swap(p1, p2);
  if(p3[0] > p4[0])swap(p3, p4);
  if(p1[0] < px + EPS && p2[0] > px - EPS
      && p3[0] < px + EPS && p4[0] > px - EPS)return {px, py};
  return {-1, -1};
}
