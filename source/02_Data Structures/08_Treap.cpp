mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
template<typename Elm> struct Treap {
  struct Node {
    Elm val, sum; int prior, sz; Node *le, *ri;
    Node(Elm val) : val(val), sum(val), prior(rng()), sz(1),
        le(nullptr), ri(nullptr) {}
    void update() {
      sum = val; sz = 1;
      if (le) {sum += le->sum; sz += le->sz;}
      if (ri) {sum += ri->sum; sz += ri->sz;}
    }
  };

  Node *root;
  Treap() : root(nullptr) {}
  int getSize(Node *T) { return (T ? T->sz : 0); }

  void split(Node *T, Node *&L, Node *&R, int pos, int add = 0) {
    // splits T into L = [1..pos] and R = [pos+1..sz]
    if (!T) { L = R = nullptr; return; }
    int leSz = getSize(T->le);
    int imp = add + leSz;
    if (pos > imp) { split(T->ri, T->ri, R, pos, add + 1 + leSz); L = T; }
    else { split(T->le, L, T->le, pos, add); R = T; }
    T->update();
  }

  void merge(Node *&T, Node *L, Node *R) {
    // merges L and R into T, assuming that all elements in L < R
    if (!L || !R) { T = (L ? L : R); return; }
    if (L->prior >= R->prior) { merge(L->ri, L->ri, R); T = L; }
    else { merge(R->le, L, R->le); T = R; }
    T->update();
  }
  void addElement(Elm val) { Node *N = new Node(val); merge(root, root, N); }
};
