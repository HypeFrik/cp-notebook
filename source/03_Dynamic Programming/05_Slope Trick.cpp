struct SlopeTrick {
  ll minimum, negStart, posStart;
  priority_queue<ll> negSlope;
  priority_queue<ll, vector<ll>, greater<ll>> posSlope;

  SlopeTrick() : minimum(0), negStart(0), posStart(0) {}

  void makePrefixMinimum() { // O(K log K)
    // (for all i) A[i] := min{j <= i} A[j]
    posStart = 0; while (!posSlope.empty()) posSlope.pop();
  }

  void makeSuffixMinimum() { // O(K log K)
    // (for all i) A[i] := min{j >= i} A[j]
    negStart = 0; while (!negSlope.empty()) negSlope.pop();
  }

  void addIncreasing(ll x) { // O(log N)
    // (for all i > x) A[i] += (i - x)
    ll sep = (negSlope.empty()) ? (-INF) : (negSlope.top() + negStart);
    if (x >= sep || negSlope.empty()) posSlope.push(x - posStart);
    else {
      minimum += sep - x;
      negSlope.push(x - negStart);
      negSlope.pop();
      posSlope.push(sep - posStart);
    }
  }

  void addDecreasing(ll x) {
    // (for all i < x) A[i] += (x - i)
    ll sep = (posSlope.empty()) ? (INF) : (posSlope.top() + posStart);
    if (x <= sep || posSlope.empty()) negSlope.push(x - negStart);
    else {
      minimum += x - sep;
      posSlope.push(x - posStart);
      posSlope.pop();
      negSlope.push(sep - negStart);
    }
  }

  void setRangeMin(ll L, ll R) { // O(1)
    // (for all i) A[i] := min{i-L <= j <= i+R} A[j]
    if(!negSlope.empty()) negStart -= R;
    if(!posSlope.empty()) posStart += R;
  }
};
