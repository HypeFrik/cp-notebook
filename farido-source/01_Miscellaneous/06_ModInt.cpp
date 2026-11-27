#define OPER(x) friend x operator
#define ModRef  const ModInt&

template<int MOD> class ModInt {
public:
  int v;
  ModInt() : v(0) {}
  ModInt(ll _v) {
    v = int((-MOD < _v
             && _v < MOD) ? (_v) : (_v % MOD));
    if(v < 0) v += MOD;
  }

  OPER(bool) == (ModRef a, ModRef b) {
    return a.v == b.v;
  }
  OPER(bool) != (ModRef a, ModRef b) {
    return a.v != b.v;
  }
  OPER(bool) < (ModRef a, ModRef b) {
    return a.v < b.v;
  }
  OPER(bool) <= (ModRef a, ModRef b) {
    return a.v <= b.v;
  }
  OPER(bool) > (ModRef a, ModRef b) {
    return a.v > b.v;
  }
  OPER(bool) >= (ModRef a, ModRef b) {
    return a.v >= b.v;
  }

  ModInt& operator+=(ModRef a) {
    if((v += a.v) >= MOD) v -= MOD;
    return *this;
  }
  ModInt& operator-=(ModRef a) {
    if((v -= a.v) < 0) v += MOD;
    return *this;
  }
  ModInt& operator*=(ModRef a) {
    v = 1ll * v * a.v % MOD;
    return *this;
  }
  ModInt& operator/=(ModRef a) {
    return (*this) *= inverse(a);
  }

  friend ModInt pow(ModInt a, ll x) {
    ModInt res = 1;
    for(; x; x /= 2, a *= a) if(x & 1) res *= a;
    return res;
  }
  friend ModInt inverse(ModInt a) {
    return pow(a, MOD - 2);
  }

  ModInt operator+ () const {
    return ModInt(v);
  }
  ModInt operator- () const {
    return ModInt(-v);
  }
  ModInt operator++() const {
    return *this += 1;
  }
  ModInt operator--() const {
    return *this -= 1;
  }

  OPER(ModInt) + (ModInt a, ModRef b) {
    return a += b;
  }
  OPER(ModInt) - (ModInt a, ModRef b) {
    return a -= b;
  }
  OPER(ModInt)* (ModInt a, ModRef b) {
    return a *= b;
  }
  OPER(ModInt) / (ModInt a, ModRef b) {
    return a /= b;
  }

  OPER(istream&) >> (istream& is, ModInt& v) {
    return is >> v.v;
  }
  OPER(ostream&) << (ostream& os, ModRef  v) {
    return os << v.v;
  }
};
