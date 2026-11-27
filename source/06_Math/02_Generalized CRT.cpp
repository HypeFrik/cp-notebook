ll extgcd(ll a,ll b,ll &x,ll &y){
  if (b == 0) return x=1,y=0,a;
  ll d = extgcd(b,a%b,y,x);
  y -= a/b*x;
  return d;
}
// O(log min(m, n))
ll crt(ll a, ll m, ll b, ll n) {
  if (n > m) {swap(a,b); swap(m,n); }
  ll x, y, g = extgcd(m,n,x,y);
  if ((a-b)%g != 0) return -1;
  x = (b-a)%n*x%n/g*m+a;
  return x<0 ? x+m*n/g : x;
}
