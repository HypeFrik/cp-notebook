namespace prime_sieve {
  int _MAX;
  int* primeFactor;
  vector<int> primes;
  bool has_init = false;

  void init(int n) {
    _MAX = n;
    primeFactor = new int[n + 1];
    has_init = true;
  }

  void prepareFactor() {
    assert(has_init);
    for(int i = 2; i <= _MAX; i++) primeFactor[i] = i;
    for(int i = 2; i <= _MAX; i++) {
      if(i == primeFactor[i]) primes.push_back(i);
      int p = primeFactor[i];
      for(int j : primes) {
        if(j > p || j * i > _MAX) break;
        primeFactor[i * j] = j;
      }
    }
  }

  bool is_prime(int n) {
    return primeFactor[n] == n;
  }

  vector<int>& primeFactors(int n) {
    vector<int>* list = new vector<int>;
    if(1 ^ n & 1) {
      list->push_back(2);
      n /= (n & (-n));
    }
    while(n > 1) {
      int p = primeFactor[n];
      list->push_back(p);
      while(n % p == 0) n /= p;
    }
    return *list;
  }

  int* phi;
  void preparePhi() {
    assert(has_init);
    phi = new int[_MAX + 1];
    phi[1] = 1;
    for(int i = 2; i <= _MAX; i++) {
      if(1 ^ i & 1) {
        int lowbit = (i & -i);
        phi[i] = phi[i / lowbit] * (lowbit >> 1);
      } else {
        int p = primeFactor[i];
        int i2 = i;
        while(i2 % p == 0) i2 /= p;
        if(i2 == 1) phi[i] = (i / p) * (p - 1);
        else phi[i] = phi[i2] * phi[i / i2];
      }
    }
  }
}
