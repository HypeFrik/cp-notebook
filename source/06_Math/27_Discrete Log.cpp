// smallest x wher a^x = b mod m
ll solve(ll a, ll b, ll m) { // O(sqrt m)
  a %= m, b %= m; ll n = isqrt(m) + 1;
  ll an = 1;
  for (ll i = 0; i < n; i++) an = mul(an, a, m);
  unordered_map<ll, ll> vals;
  for (ll q = 0, cur = b; q <= n; q++) {
    vals[cur] = q;
    cur = mul(cur, a, m);
  }
  for (ll p = 1, cur = 1; p <= n; p++) {
    cur = mul(cur, an, m);
    if (vals.count(cur)) return n*p - vals[cur];
  }
  return -1;
}
