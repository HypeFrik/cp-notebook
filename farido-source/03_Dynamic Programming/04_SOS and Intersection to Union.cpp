void SOS(int N, vector<int>& v) {
  int M = (1 << N);
  for(int i = 0; i < N; i++) {
    for(int msk = 0; msk < M; msk++) {
      if(msk & (1 << i)) v[msk] += v[msk ^ (1 << i)];
    }
  }
}

void inverseSOS(int N, vector<int>& v) {
  int M = (1 << N);
  for(int msk = 0; msk < M; msk++) {
    if(__builtin_popcount(msk) & 1) v[msk] *= -1;
  }
  SOS(N, v);
  for(int msk = 0; msk < M; msk++) {
    if(__builtin_popcount(msk) & 1) v[msk] *= -1;
  }
}

vector<int> intersectionToUnion(int N,
                                vector<int>& I) {
  // I(x)   = intersection of all bits of x
  // E(x)   = exact value of all bits of x
  // inv(x) = elements that are not in the submask of x
  // U(x)   = union of all bits of x = sum[E(*)] - inv(!x)
  int M = (1 << N);
  vector<int> E, inv, U;
  E = inv = U = vector<int>(M);
  int sum = 0;
  for(int i = 0; i < m; i++) E[i] = I[(m - 1) ^ i];
  inverseSOS(n, E);
  for(int i = 0; i < m; i++) sum += E[i];
  for(int i = 0; i < m;
      i++) inv[i] = E[(m - 1) ^ i];
  SOS(n, inv);
  for(int i = 0; i < m;
      i++) U[i] = sum - inv[(m - 1) ^ i];
  return U;
}