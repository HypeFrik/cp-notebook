#include <bits/stdc++.h>
using namespace std;

#define rep(i,n,N)    for(int i=(n);i<=(N);++i)
#define For(i,n,N)    for(int i=(n);i< (N);++i)
#define rap(i,n,N)    for(int i=(n);i>=(N);--i)
#define rip(i,n,N,V)  for(int i=(n);i<=(N);i+=V)

using vi    = vector<int>;
using ll    = long long;
using ld    = long double;
using ull   = unsigned long long;
using lll   = __int128;
using pii   = pair<int, int>;
using pll   = pair<ll, ll>;
using pld   = pair<ld, ld>;
using plll  = pair<lll, lll>;

#define fi   first
#define se   second
#define ff   fi.fi
#define fs   fi.se
#define sf   se.fi
#define ss   se.se
#define mp   make_pair
#define pb   push_back
#define pob  pop_back
#define pf   push_front
#define pof  pop_front

#define endl         '\n'
#define clz(x)       (1<<(31-__builtin_clz(x)))
#define all(x)       x.begin(),x.end()
#define ari(x)       array<int,x>
#define arll(x)      array<ll,x>
#define mems(x, y)   memset(x, y, sizeof x)
#define debug(x)     cout << #x << " = " << (x) << endl
#define debugV(v, x) cout << #v << "[" << (x) \
                     << "] = " << (v[x]) << endl
#define out(x,y)     cout << ">> " << (x) << " " \
                     << (y) << endl
                     
#ifdef LOCAL
#define DEBUG(...) __VA_ARGS__;
#else
#define DEBUG(...)
#endif

template<class A, class B>
ostream& operator<<(ostream& os, const pair<A, B>& p) {
  return os << '(' << p.fi << ',' << p.se << ')';
}
template<class T>
ostream& operator<<(ostream& os, const vector<T>& v) {
  os << '{'; bool osu = 1;
  for(auto& i : v) {
    if(!osu) os << ',';
    os << i; osu = 0;
  }
  return os << '}';
}
template<class T, ull size>
ostream& operator<<(ostream& os, const array<T, size>& v) {
  os << '{'; bool osu = 1;
  for(auto& i : v) {
    if(!osu) os << ',';
    os << i; osu = 0;
  }
  return os << '}';
}

int main() {
  ios_base::sync_with_stdio(false); cin.tie(NULL);
  return 0;
}
