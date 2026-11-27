namespace MCBM{ // O(VE)
    int match[MAX];
    bool vis[MAX];
    vi v[MAX];
    int aug(int l) {
        if(vis[l]) return 0;
        vis[l] = 1;
        for(auto r : v[l]) if(match[r] == -1 || aug(match[r])) {
            match[r] = l;
            return 1;
        }
        return 0;
    } // do not forget to reset vis[]
    
    vi cover(int n, int m) { // Backtrack mincover
        mems(match, -1);
        int res = 0;
        rep(i, 1, n)mems(vis, 0), res += aug(i);
        vector<bool> lfound(n + 1, true), seen(m + 1, false);
        rep(i, 1, m) if(match[i] != -1) lfound[match[i]] = false;
        vi q, cover;
        rep(i, 1, n) if(lfound[i]) q.pb(i);
        while(!q.empty()) {
            int i = q.back();
            q.pop_back();
            lfound[i] = 1;
            for(int e : v[i]) if(!seen[e] && match[e] != -1) {
                seen[e] = true;
                q.pb(match[e]);
            }
        }
        rep(i, 1, n) if(!lfound[i]) cover.pb(i);
        rep(i, 1, m) if(seen[i]) cover.pb(n + i);
        assert(cover.size() == res);
        return cover;
    }
}
