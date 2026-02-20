int n, m, a[MX][MX], st[MX][MX][LMX][LMX];
void obtST () {
  for (int i = 0; i < n; i++) for (int j = 0; j < m; j++)
    st[i][j][0][0] = a[i][j];
  for (int i = 0; i < n; i++)
    for (int l = 1; l < LMX; l++)
      for (int j = 0; j + (1 << l) <= m; j++)
        st[i][j][0][l] = max(st[i][j][0][l-1], st[i][j+(1<<(l-1))][0][l-1]);
  for (int k = 1; k < 10; k++)
    for (int i = 0; i + (1 << k) <= n; i++)
      for (int l = 0; l < 10; l++)
        for (int j = 0; j + (1 << l) <= m; j++)
          st[i][j][k][l] = max(st[i][j][k-1][l], st[i+(1<<(k-1))][j][k-1][l]);
}
int query (int x1, int y1, int x2, int y2) {
  int lx = log2(x2-x1+1);
  int ly = log2(y2-y1+1);
  return max({
    st[x1][y1][lx][ly],
    st[x2-(1<<lx)+1][y1][lx][ly],
    st[x1][y2-(1<<ly)+1][lx][ly],
    st[x2-(1<<lx)+1][y2-(1<<ly)+1][lx][ly]
  });
}
