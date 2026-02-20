int t, n, u[MX], v[MX], w[MX], stsz[MX], lvl[MX], p[MX];
int chhead[MX], stpos[MX], cn = 0; vi adj[MX]; ST st;
//Precal lvl, stsz y p (parent)
void obtHLD (int u, int ch) {
  chhead[u] = ch, stpos[u] = ++cn;
  int mx = 0, ind = -1;
  for (int v : adj[u])
    if (v != p[u] && stsz[v] > mx)
      mx = stsz[v], ind = v;
  if (mx) obtHLD(ind, ch);
  for (int v : adj[u])
    if (v != p[u] && v != ind) obtHLD(v, v);
}
int queryHLD (int a, int b) {
  int res = 0;
  while (chhead[a] != chhead[b]) {
    if (lvl[chhead[a]] < lvl[chhead[b]]) swap(a, b);
    res = max(res, st.query(1, cn, 1, stpos[chhead[a]], stpos[a]));
    a = p[chhead[a]];
  }
  if (lvl[a] > lvl[b]) swap(a, b);
  if (a == b) return res;
  return max(res, st.query(1, cn, 1, stpos[a] + 1, stpos[b]));
}
