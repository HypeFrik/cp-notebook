// Node = j(idx), l(start), r(end)
// needs cost(l,r)+cost(l+1,r+1) <= cost(l,r+1)+cost(l+1,r)
// for all l < r 
// O(N)
pair<double, int> sim(double jacky){
    vector<pair<double, int>> dp(n + 1, {INF, INF});
    dp[0] = {0, 0};
    deque<Node> dq;
    dq.push_back({0, 1, n});
    for(int i = 1; i <= n; i++){
        while(!dq.empty() && dq.front().r < i) dq.pop_front();
        dq.front().l = i;
        dp[i].first = dp[dq.front().j].first + getCost(dq.front().j + 1, i) + jacky;
        dp[i].second = dp[dq.front().j].second + 1;
        if(i == n) break;
        while(!dq.empty() && !is_better(eval(dq.back().j, dq.back().l), eval(i, dq.back().l))) dq.pop_back();
        if(dq.empty()){
            dq.push_back({i, i + 1, n});
            continue;
        }
        dq.back().r = n;
        auto [j, L, R] = dq.back();
        dq.pop_back();
        int l = L, r = R;
        int ret = r;
        while(l <= r){
            int m = (l + r) / 2;
            if(!is_better(eval(j, m), eval(i, m))){
                r = m - 1;
                ret = r;
            }else l = m + 1;
        }
        dq.push_back({j, L, ret});
        if(ret < R) dq.push_back({i, ret + 1, R});
    }
    return dp[n];
}