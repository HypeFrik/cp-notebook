template<int len = 1>
void solve(int n, vector<int>&a) {
    if (len <= n) {
        solve<min(len * 2, maxn + 5)>(n, a);
        return;
    }
 
    bitset<len> dp;
    // solve in this
}
