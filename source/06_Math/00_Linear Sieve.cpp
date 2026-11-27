int lpf[n + 1];
vector<int> primes;
void sieve() {
  for (int i = 2; i <= n; i++) {
    if (lpf[i] == 0) {
        primes.push_back(i);
        lpf[i] = i;
    } 
    int p = lpf[i];
    for (int j : primes) {
      if (j > p || j * i > n) break;
      lpf[i * j] = j;
    }
  }
}
