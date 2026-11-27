const int HASH_NUM = 2;
const int MAX_N = 1e6 + 5;

const array<int, HASH_NUM>P = {37, 177013};
const array<int, HASH_NUM>MOD = {1000000009, 420691273};
const array<int, HASH_NUM>INIT = {0, 0};
array<array<int, HASH_NUM>, MAX_N>pw, iv;
array<int, HASH_NUM>IP;

int multi(ll a, ll b, int MOD) {
  return ((a % MOD) * (b % MOD)) % MOD;
}

int pangkat(int b, int e, int MOD) {
  if(e == 0) return 1;
  int tmp = pangkat(b, e / 2, MOD);
  if(e & 1) return multi(multi(tmp, tmp, MOD), b,
                           MOD);
  return multi(tmp, tmp, MOD);
}

void precomp() {
  for(int i = 0; i < HASH_NUM; i++)
    IP[i] = pangkat(P[i], MOD[i] - 2, MOD[i]);
  for(int i = 0; i < MAX_N; i++) {
    for(int k = 0; k < HASH_NUM; k++) {
      pw[i][k] = (i ? ((ll)pw[i - 1][k] * P[k]) %
                  MOD[k] : 1);
      iv[i][k] = (i ? ((ll)iv[i - 1][k] * IP[k]) %
                  MOD[k] : 1);
    }
  }
}

struct Hasher {
  int N;
  string S;
  vector<array<int, HASH_NUM>>h;

  int conv(char c) {
    if('a' <= c && c <= 'z') return (c - 'a' + 1);
    else if('A' <= c
            && c <= 'Z') return (c - 'A' + 27);
    else return (c - '0' + 53);
  }

  Hasher() {}
  Hasher(string &s): N(s.length()), S(s) {
    h.resize(N);
    for(int i = 0; i < N; i++) {
      for(int k = 0; k < HASH_NUM; k++) {
        h[i][k] = (i ? h[i - 1][k] : 0);
        h[i][k] += (1LL * conv(s[i]) * pw[i][k]) % MOD[k];
        if(h[i][k] >= MOD[k]) h[i][k] -= MOD[k];
      }
    }
  }

  array<int, HASH_NUM>getHash(int l, int r) {
    array<int, HASH_NUM>res = {};
    for(int k = 0; k < HASH_NUM; k++) {
      res[k] += (1LL * h[r][k] - (l ? (h[l - 1][k]) : 0)
                 + MOD[k]);
      if(res[k] >= MOD[k]) res[k] -= MOD[k];
      res[k] = ((ll)res[k] * iv[l][k]) % MOD[k];
    }
    return res;
  }
};

bool isLarger(Hasher &a, Hasher &b) {
  if(a.N > b.N) return !isLarger(b, a);
  int l = 0, r = a.N - 1, idx = r;
  while(l <= r) {
    int mid = (l + r) / 2;
    if(a.getHash(0, mid) != b.getHash(0, mid)) {
      idx = mid;
      r = mid - 1;
    } else
      l = mid + 1;
  }
  if(idx >= a.N) return (a.N > b.N);
  return (a.S[idx] > b.S[idx]);
}

// JANGAN LUPA PANGGIL PRECOMP