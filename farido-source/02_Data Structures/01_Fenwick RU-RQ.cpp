FenwickTree F1, F2;
void update(int l, int r, ll val) {
  F1.update(l, val);
  F1.update(r + 1, -val);
  F2.update(l, val * (l - 1));
  F2.update(r + 1, -val * r);
}
ll query(int idx) {
  return F1.query(idx) * idx - F2.query(idx);
}