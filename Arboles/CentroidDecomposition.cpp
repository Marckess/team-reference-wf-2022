/* stsz[u] = size_subtree_u, p[u] = parent of u*/
vi adj[MX];
bitset<MX> cent;
int descomp (int u) {
  int tam = 1;
  for (int v : adj[u]) if (!cent[v]) tam += stsz[v];
  while (1) {
    int ind = -1;
    for (int v : adj[u])
      if (!cent[v] && 2 * stsz[v] > tam) ind = v;
    if (ind == -1) break;
    stsz[u] = tam - stsz[ind];
    u = ind;
  }
  cent[u] = 1;
  //Operation here
  for (int v : adj[u]) if (!cent[v]) p[descomp(v)] = u;
  return u;
}
