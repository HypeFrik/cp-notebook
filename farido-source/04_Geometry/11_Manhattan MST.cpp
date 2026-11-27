int n;
struct Pos {
  int x, y, dif, sum, id;
} p[MAX];
vector<int> BIT;
vector<array<int, 3>> Edges;
bool sortpoint(Pos a, Pos b) {
  return (a.x != b.x) ? a.x > b.x : a.y > b.y;
}
int GetNearest(int x) {
  int ret = -1;
  for(int i = x; i >= 1; i -= i & -i) {
    if(BIT[i] != -1 && (ret == -1
                        || p[BIT[i]].sum < p[ret].sum))
      ret = BIT[i];
  }
  return ret;
}
void Insert(int x, int id) {
  for(int i = x; i <= (int)BIT.size() - 1;
      i += i & -i) {
    if(BIT[i] == -1
        || p[id].sum < p[BIT[i]].sum) BIT[i] = id;
  }
}
void AddEdges() {
  vector<int> axis;
  axis.pb(INT_MIN);
  For(i, 0, n)axis.pb(p[i].dif);
  sort(all(axis));
  axis.erase(unique(all(axis)), axis.end());
  sort(p, p + n, sortpoint);
  BIT = vector<int>(axis.size(), -1);
  For(i, 0, n) {
    int pos = lower_bound(all(axis),
                          p[i].dif) - axis.begin();
    int j = GetNearest(pos);
    if(j != -1)Edges.pb({p[j].sum - p[i].sum, p[i].id, p[j].id});
    Insert(pos, i);
  }
}
inside_main() {
  For(i, 0, n)cin >> p[i].x >> p[i].y, p[i].id = i;
  For(i, 0, 4) {
    For(j, 0, n) {
      if(i & 1)swap(p[j].x, p[j].y);
      else if(i == 2)p[j].x = -p[j].x;
      p[j].sum = p[j].x + p[j].y;
      p[j].dif = p[j].x - p[j].y;
    }
    AddEdges();
  } // Do normal MST
}