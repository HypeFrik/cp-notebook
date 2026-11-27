struct palindromeTree {
  int maxn, sigma = 26;
  vector<int> len, link, slink, diff, series_cut,
         mn_cut;
  vector<vector<int>> to;
  vector<char> s;
  int sz = 0, last = 0, n = 0;

  // IMPORTANT _MAXN = N + 2
  palindromeTree(int _MAXN) : maxn(_MAXN),
    len(_MAXN), link(_MAXN), slink(_MAXN),
    diff(_MAXN), series_cut(_MAXN), s(_MAXN) {
    mn_cut.resize(maxn + 2, 1e9);
    to.resize(maxn + 2, vector<int> (sigma));
    s[n++] = -1;
    link[0] = 1;
    len[1] = -1;
    sz = 2;
    mn_cut[0] = 0;
  }
  int get_link(int v) {
    while(s[n - len[v] - 2] != s[n - 1]) v = link[v];
    return v;
  }
  void add_letter(char c) {
    s[n++] = c -= 'a';
    last = get_link(last);
    if(!to[last][c]) {
      len[sz] = len[last] + 2;
      link[sz] = to[get_link(link[last])][c];
      diff[sz] = len[sz] - len[link[sz]];
      if(diff[sz] == diff[link[sz]])
        slink[sz] = slink[link[sz]];
      else
        slink[sz] = link[sz];
      to[last][c] = sz++;
    }
    last = to[last][c];
    min_cut_process();
  }
  void min_cut_process() {
    for(int v = last; len[v] > 0; v = slink[v]) {
      series_cut[v] = mn_cut[n - 1 - (len[slink[v]] +
                                      diff[v])];
      if(diff[v] == diff[link[v]])
        series_cut[v] = min(series_cut[v],
                            series_cut[link[v]]);
      mn_cut[n - 1] = min(mn_cut[n - 1],
                          series_cut[v] + 1);
    }
  }
  int get_min_cut() {
    return mn_cut[n - 1];
  }
  int get_longest_suffix_palindrome() {
    return len[last];
  }
};