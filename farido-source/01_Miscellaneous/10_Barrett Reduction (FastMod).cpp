using ull = unsigned long long;
struct FastMod {
  ull b, m;
  FastMod(ull b) : b(b),
    m(ull((lll(1) << 64) / b)) {}
  ull reduce(ull a) {
    ull q = (ull)((lll(m) * a) >> 64);
    ull r = a - q * b;
    return r >= b ? r - b : r;
  }
};
