

inline vector<I> sin(vector<I> a) {
    int n = 1; while (n < (int)a.size()) n <<= 1;

    for (int i = 0; i < n; i++)
        a[i] = 1ll * a[i] * Imaginary % MOD;
    vector<I> t = exp(a), ans = t;
    t = inverse(t);
    int inv = power(2*Imaginary, MOD-2);
    for (int i = 0; i < n; i++)
        ans[i] = (1ll * (ans[i] - t[i]) * inv % MOD + MOD) % MOD;
    return ans;
}

inline vector<I> cos(vector<I> a){
    int n = 1; while (n < (int)a.size()) n <<= 1;

    for (int i = 0; i < n; i++)
        a[i] = 1ll * a[i] * Imaginary % MOD;
    vector<I> t = exp(a), ans = t;
    t = inverse(t);
    int inv2 = power(2, MOD-2);
    for (int i = 0; i < n; i++)
        ans[i] = 1ll * (ans[i] + t[i]) * inv2 % MOD;
    return ans;
}