// XOR Basis for INC 2025 H O(M)
const auto insert = [&](int x, int idx) -> void {
  for(int b = M - 1; b >= 0; b--) {
    if((x >> b) & 1) {
      if(!basis[b]) {
        basis[b] = x;
        pos[b] = idx;
        return;
      }
      if(pos[b] < idx) {
        swap(basis[b], x);
        swap(pos[b], idx);
      }
      x ^= basis[b];
    }
  }
};

const auto getPos = [&](int x) -> int {
  int ret = INF;
  for(int b = M - 1; b >= 0; b--) {
    if((x >> b) & 1) {
      if(!basis[b]) return 0;
      x ^= basis[b];
      ret = min(ret, pos[b]);
    }
  }
  return x ? 0 : ret;
};