int generator(int p) {
  // Finds the primitive root modulo p
  vector<int> fact;
  int phi = p - 1, n = phi;
  for(int i = 2; i * i <= n; ++i) if(n % i == 0) {
      fact.push_back(i);
      while(n % i == 0) n /= i;
    }
  if(n > 1) fact.push_back(n);
  for(int res = 2; res <= p; ++res) {
    bool ok = true;
    for(int factor : fact) if(powmod(res,
                                       phi / factor, p) == 1) {
        ok = false;
        break;
      }
    if(ok) return res;
  }
  return -1;
}
vector<int> discrete_root(int n, int k, int a) {
  // Finds all numbers x such that x^k = a (mod n)
  if(a == 0) return {0};
  vector<int> ans;
  int g = generator(n), sq = (int) sqrt(n + .0) + 1;
  vector<pair<int, int>> dec(sq);
  for(int i = 1; i <= sq; ++i)
    dec[i - 1] = {powmod(g, i * sq * k % (n - 1), n), i};
  sort(dec.begin(), dec.end());
  int any_ans = -1;
  for(int i = 0; i < sq; ++i) {
    int my = powmod(g, i * k % (n - 1), n) * a % n;
    auto it = lower_bound(all(dec), make_pair(my, 0));
    if(it != dec.end() && it->first == my) {
      any_ans = it->second * sq - i;
      break;
    }
  }
  if(any_ans == -1) return {};
  int delta = (n - 1) / gcd(k, n - 1);
  for(int cur = any_ans % delta; cur < n - 1;
      cur += delta)
    ans.push_back(powmod(g, cur, n));
  sort(ans.begin(), ans.end());
  return ans;
}