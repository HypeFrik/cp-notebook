vector<int> prime, v[MAX];
bool composite[MAX];
int mobius[MAX];
void sieve(int n) {
  mobius[1] = 1;
  rep(i, 1, n)v[i].pb(1);
  rep(i, 2, n) {
    if(!composite[i]) {
      prime.pb(i);
      mobius[i] = -1;
    }
    for(int j = 0; j < prime.size()
        && prime[j] * i <= n; ++j) {
      composite[prime[j] * i] = 1;
      if(i % prime[j] == 0) break;
      mobius[prime[j] * i] = -mobius[i];
    }
    if(mobius[i])
      rip(j, i, n, i)v[j].pb(i);
  }
  return;
}
