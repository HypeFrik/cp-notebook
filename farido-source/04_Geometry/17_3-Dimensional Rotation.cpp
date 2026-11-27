// The result of rotating the point (x,y,z) about the line through
// (a,b,c) with *unit* direction vector <u,v,w> by the angle theta.

inline ard(3) rot(ard(3) A, ard(3) dir, ard(3) p,
                  double ag) {
  double a, b, c, u, v, w, x, y, z;
  a = A[0], b = A[1], c = A[2];
  u = dir[0], v = dir[1], w = dir[2];
  x = p[0], y = p[1], z = p[2];
  p[0] = (a * (v * v + w * w)
          - u * (b * v + c * w - u * x - v * y - w * z)) *
         (1. - cos(ag))
         + x * cos(ag) + (-c * v + b * w - w * y + v * z) *
         sin(ag);
  p[1] = (b * (u * u + w * w)
          - v * (a * u + c * w - u * x - v * y - w * z)) *
         (1. - cos(ag))
         + y * cos(ag) + (c * u - a * w + w * x - u * z) *
         sin(ag);
  p[2] = (c * (u * u + v * v)
          - w * (a * u + b * v - u * x - v * y - w * z)) *
         (1. - cos(ag))
         + z * cos(ag) + (-b * u + a * v - v * x + u * y) *
         sin(ag);
  return p;
}