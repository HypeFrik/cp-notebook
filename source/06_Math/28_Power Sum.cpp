MintC powerSum(int pwr, int terms) { // O(pwr*logMOD)
  vector<MintC> y = {0};
  for (int i = 1; i <= pwr + 1; i++) {
    y.push_back(y.back() + pow(MintC(i), pwr));
  }
  int n = y.size();
  if (terms < n) return y[terms];
  MintC ans = 0, k = 1, x = terms;
  for (int j = 1; j < n; j++) k *= MintC(x - j) / MintC(-j);
  for (int i = 0; i < n; i++) {
    ans += y[i] * k;
    if (i + 1 >= n) break;
    k *= MintC(x - i) / MintC(x - (i + 1));
    k *= MintC(i - (n - 1)) / MintC(i + 1);
  }
  return ans;
}
