typedef int treap;
typedef pair<treap, treap> ptt;
ptt p, q;
treap root;
int w, total, x[MAXN], s[MAXN], L[MAXN], R[MAXN], reversed[MAXN];
void clean() {
  forn(i, total + 1)
    reversed[i] = L[i] = R[i] = 0;
  total = 1, root = 0;
}
int size(treap t) { return t ? s[t] : 0; }
int Random() { return (rand() << 15) + rand(); }
void update(treap t) {
  if(!t) return;
  s[t] = 1 + size(L[t]) + size(R[t]);
}
void push(treap t) {
  if(!t || !reversed[t]) return;
  swap(L[t], R[t]);
  reversed[t] = 0;
  if(L[t]) reversed[ L[t] ] ^= 1;
  if(R[t]) reversed[ R[t] ] ^= 1;
}
treap new_treap(const int& v, const treap& l = 0, const treap& r = 0) {
  s[total] = 1; x[total] = v;
  L[total] = l; R[total] = r;
  update(total);
  return total++;
}
treap merge(treap a, treap b) {
  push(a); push(b);
  if(!a || !b) return !a ? b : a;
  if(Random() % (size(a) + size(b)) < size(a)) {
    R[a] = merge(R[a], b);
    update(a);
    return a;
  }
  L[b] = merge(a, L[b]); update(b);
  return b;
}
void split(treap t, int k, treap &l, treap &r) {
  push(t);
  if(!t) { l = r = 0; return; }
  if(1 + size(L[t]) <= k) {
    split(R[t], k - size(L[t]) - 1, R[t], r); l = t;
  } else {
    split(L[t], k, l, L[t]); r = t;
  }
  update(t);
}
void insert(int pos,int val) {
  treap n = new_treap(val);
  split(root, pos, p.fi, p.se);
  root = merge(p.fi, n);
  root = merge(root, p.se);
}
void remove(int pos) {
  split(root, pos, p.fi, p.se);
  split(p.se, 1, q.fi, q.se);
  root = merge(p.fi, q.se);
}
int query(int a, int b) {
  split(root, a, p.fi, p.se);
  split(p.se, b - a + 1, q.fi, q.se);
  int ans = x[q.fi];
  root = merge(p.fi, q.fi);
  root = merge(root, q.se);
  return ans;
}
