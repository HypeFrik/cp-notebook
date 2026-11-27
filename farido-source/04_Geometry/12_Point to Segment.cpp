inline double pointToSegment(ard(2) a, ard(2) b,
                             ard(2) o) {
//  if origin != {0,0}
  a[0] -= o[0], a[1] -= o[1];
  b[0] -= o[0], b[1] -= o[1];
  b[0] -= a[0], b[1] -= a[1];
  a[0] = -a[0], a[1] = -a[1];
  double len = hypot(b[0], b[1]);
  if(len < EPS)return hypot(a[0], a[1]);
  double prj = (a[0] * b[0] + a[1] * b[1]) /
               len; // a.b / len(b)
  a[0] = -a[0], a[1] = -a[1];
  if(prj <= 0. || prj >= len)
    return min(hypot(a[0], a[1]),
               hypot(b[0] + a[0], b[1] + a[1]));
  a[0] += b[0] / len * prj,
          a[1] += b[1] / len * prj;
  return hypot(a[0], a[1]);
}
