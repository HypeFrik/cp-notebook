// O(sqrt(N))
for (int i = 1, la; i <= n; i = la + 1) {
    la = n / (n / i);
}