namespace FFT {
#define I  int
#define LL  long long

// =============== Adjust the constants here ================ //
  const int LN = 23; // 24
  const int N = 1 << LN;
// `MOD` must be of the form 2**`LN` * k + 1, where k odd.
  const int MOD = 998244353; // 2**23 * 119 + 1.
//const I MOD = 9223372036737335297; // 2**24 * 54975513881 + 1.
  const int PRIMITIVE_ROOT =
    3; // Primitive root modulo `MOD`.
// ==================== End of constants ==================== //

  I root[N];

  inline I power(I x, I y) {
    I ret = 1;
    for(; y; y >>= 1, x = (LL)x * x % MOD)
      if(y & 1) ret = (LL)ret * x % MOD;
    return ret;
  }

  inline void init_fft() {
    const I UNITY = power(PRIMITIVE_ROOT,
                          (MOD - 1) >> LN);
    root[0] = 1;
    for(int i = 1; i < N; i++)
      root[i] = (LL)UNITY * root[i - 1] % MOD;
    return;
  }

// n = 2^k is the length of polynomial
  inline void fft(I n, vector<I>& a, bool invert) {
    for(int i = 1, j = 0; i < n; i++) {
      int bit = n >> 1;
      for(; j >= bit; bit >>= 1) j -= bit;
      j += bit;
      if(i < j) swap(a[i], a[j]);
    }
    for(int len = 2; len <= n; len <<= 1) {
      I wlen = (invert ? root[N - N / len] : root[N /
        len]);
      for(int i = 0; i < n; i += len) {
        I w = 1;
        for(int j = 0; j < (len >> 1); j++) {
          unsigned I u = a[i + j];
          unsigned I v = (LL)a[i + j + len / 2] * w % MOD;
          a[i + j] = (u + v) % MOD;
          a[i + j + len / 2] = (u - v + MOD) % MOD;
          w = (LL)w * wlen % MOD;
        }
      }
    }
    if(invert) {
      I inv = power(n, MOD - 2);
      for(int i = 0; i < n;
          i++) a[i] = (LL)a[i] * inv % MOD;
    }
    return;
  }

#undef I
#undef LL
} // end of namespace FFT

namespace Polynomial {
  using namespace FFT;
#define I  int
#define LL  long long
  const int Imaginary  = 86583718;

  inline vector<I> multiply(vector<I> a,
                            vector<I> b) {
    int n = 1, as = a.size(), bs = b.size();
    while(n <= as + bs - 2) n <<= 1;
    vector<I> c;
    a.resize(n, 0);
    b.resize(n, 0);
    c.resize(n);
    fft(n, a, false);
    fft(n, b, false);
    for(int i = 0; i < n; ++i)
      c[i] = (LL)a[i] * b[i] % MOD;
    fft(n, c, true);
    return c;
  }

  inline vector<I> inverse(vector<I> a) {
    int n = 1;
    while(n < (int)a.size()) n <<= 1;
    vector<I> b = {power(a[0], MOD - 2)};
    for(int l = 2; l <= n; l <<= 1) {
      vector<I> t(l << 1);
      for(int i = 0; i < l; i++) t[i] = a[i];
      b.resize(l << 1, 0);
      fft(l << 1, t, false);
      fft(l << 1, b, false);
      for(int i = 0; i < (l << 1); i++)
        b[i] = ((2 - 1ll * t[i] * b[i]) % MOD * b[i] % MOD
                + MOD) % MOD;
      fft(l << 1, b, true);
      b.resize(l);
    }
    return b;
  }

  inline vector<I> integral(vector<I> a) {
    int n = a.size();
    for(int i = n - 1; i >= 1; i--)
      a[i] = 1ll * a[i - 1] * power(i, MOD - 2) % MOD;
    a[0] = 0;
    return a;
  }

  inline vector<I> derivative(vector<I> a) {
    int n = a.size();
    for(int i = 0; i < n - 1; i++)
      a[i] = 1ll * a[i + 1] * (i + 1) % MOD;
    a[n - 1] = 0;
    return a;
  }

  inline vector<I> ln(vector<I> a) {
    int n = 1;
    while(n < (int)a.size()) n <<= 1;
    vector<I> b = inverse(a);
    a = derivative(a);
    a.resize(n << 1);
    b.resize(n << 1);
    a = multiply(a, b);
    a.resize(n);
    return integral(a);
  }

  inline vector<I> exp(vector<I> a) {
    int n = 1;
    while(n < (int)a.size()) n <<= 1;
    vector<I> b = {1};
    for(int l = 2; l <= n; l <<= 1) {
      b.resize(l);
      vector<I> t = ln(b);
      for(int i = 0; i < l; i++)
        t[i] = (a[i] - t[i] + MOD) % MOD;
      t[0] = (t[0] + 1) % MOD;
      t.resize(l << 1);
      b.resize(l << 1);
      b = multiply(t, b);
      b.resize(l);
    }
    return b;
  }

  inline vector<I> sqrt(vector<I> a) {
    int n = 1;
    while(n < (int)a.size()) n <<= 1;
    vector<I> b{1};
    int inv2 = pow(2, MOD - 2);
    for(int l = 2; l <= n; l <<= 1) {
      b.resize(l);
      vector<I> t = inverse(b), r(l << 1);
      t.resize(l << 1);
      for(int i = 0; i < l; i++) r[i] = a[i];
      t = multiply(t, r);
      for(int i = 0; i < l; i++)
        b[i] = 1ll * (b[i] + t[i]) * inv2 % MOD;
    }
    return b;
  }

#undef I
#undef LL
} // end of namespace Polynomial
