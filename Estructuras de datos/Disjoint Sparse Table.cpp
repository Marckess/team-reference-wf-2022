int n,p,tl[MX][LMX], tr[MX][LMX], a[MX];
void constr () {
  for (int j = 0; (1 << j) <= n; j++) {
    int sz = 1 << j, mk = sz - 1;
    for (int i = 0, acu = 1; i < n; i++) {
      tl[i][j] = (acu *= a[i]) %= p;
      if ((i & mk) == mk) acu = 1;
    }
    for (int i = n - 1, acu = 1; i >= 0; i--) {
      tr[i][j] = (acu *= a[i]) %= p;
      if ((i & mk) == 0) acu = 1;
    }
  }
}
int query (int l, int r) {
  if (l == r) return a[l] % p;
  int i = 31 - __builtin_clz(l ^ r);
  return ((ll)tl[r][i] * (ll)tr[l][i]) % p;
}
