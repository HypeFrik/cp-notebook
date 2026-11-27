//Note : query push update push, merge push L R, split push T, Node* tmp = new Node(x)

mt19937 rng(
  chrono::steady_clock::now().time_since_epoch().count());

struct Treap {
  struct Node {
    ll val, sum;
    int prior;
    Node* lf, * rg;
    Node(ll _val) :
      val(_val), sum(val), prior(rng()), lf(nullptr),
      rg(nullptr)
    {}
    void update() {
      sum = val;
      if(lf) sum += lf->sum;
      if(rg) sum += rg->sum;
    }
  };

  Node* root;
  Treap() : root(nullptr) {}

  void split(Node* T, Node*& L, Node*& R, int sep) {
    // splits T into L = [mn..pos] and R = [pos+1..mx]
    if(!T) {
      L = R = nullptr;
      return;
    }
    if(T->pos <= sep) {
      split(T->rg, T->rg, R, sep);
      L = T;
    } else {
      split(T->lf, L, T->lf, sep);
      R = T;
    }
    T->update();
  }

  void merge(Node*& T, Node* L, Node* R) {
    // merges L and R into T, assuming that all elements in L < R
    if(!L || !R) {
      T = (L ? L : R);
      return;
    }
    if(L->prior >= R->prior) {
      merge(L->rg, L->rg, R);
      T = L;
    } else {
      merge(R->lf, L, R->lf);
      T = R;
    }
    T->update();
  }

  void update(int pos,
              ll val) {/* do with splits and merges */}
  ll query(Node* T, int L,
           int R) {/* do with splits and merges */}

  // Implicit split: need to store size of node
  int getSize(Node* T) {
    return ((!T) ? 0 : T->sz);
  }
  void split(Node *T, Node*& L, Node*& R, int sep,
             int add = 0) {
    // splits T into L = [1..sep] and R = [sep+1..sz]
    if(!T) {
      L = R = nullptr;
      return;
    }
    int curSep = add + getSize(T->lf);
    if(sep <= curSep) {
      split(T->lf, L, T->lf, sep, add);
      R = T;
    } else {
      split(T->rg, T->rg, R, sep,
            add + 1 + getSize(T->lf));
      L = T;
    }
    T->update();
  }
};
