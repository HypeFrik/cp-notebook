struct hashing { 
    int n;
    string s;
    vector<pair<ll,ll>> hsh;
    hashing(string _s) : s(_s) {
        n = (int) s.size();
        hsh.resize(n);
        hsh[0] = {s[0], s[0]};
        for (int i = 1; i < n; i++) {
            hsh[i].fi = (1LL * hsh[i - 1].first  * key[0][1] % mod[0] + s[i]) % mod[0];
            hsh[i].se = (1LL * hsh[i - 1].second * key[1][1] % mod[1] + s[i]) % mod[1];
        }
    }
    pair<ll,ll> getHash(int l, int r) {
        pair<ll,ll> R = hsh[r];
        if (l == 0) return R;
        pair<ll,ll> L = hsh[l - 1];
        R.fi = (1LL * R.first  + mod[0] - 1LL * L.first  * key[0][r - l + 1] % mod[0]) % mod[0];
        R.se = (1LL * R.second + mod[1] - 1LL * L.second * key[1][r - l + 1] % mod[1]) % mod[1];
        return R;
    }
};

