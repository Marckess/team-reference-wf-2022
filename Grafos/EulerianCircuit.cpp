const int MAXN = 1000001;
int n, id, q[MAXN], result[MAXN]; // Stores the eulerian circuit
bool directed = false;
vector<pii> lista[MAXN];
void clear() {
  id = 0;
  for(int i=0;i<n;i++)
    lista[i].clear();
}
int findNode() {
  if(!directed) {
    int last = -1, cont = 0, even = -1;
    for(int i=0;i<n && !cont;i++)
      if(lista[i].size() & 1)
        cont++;
      else if(lista[i].size() > 0)
        even = i;
    return !cont ? even : -1;
  }
  return -1;
}
void undirectedCircuit() { // O( N + M )
  int head = 0, s = findNode();
  if(s == -1) return; 
  q[head++] = s;
  while(head > 0) {
    int u = q[--head], f = 0;
    for(int i=0;i<lista[u].size();i++) {
      int v = lista[u][i].first;
      if(lista[u][i].second == 1) {
        lista[u][i].second = 0;
        q[head++] = u, q[head++] = v;
        f = 1;
        for(int j=0;j<lista[v].size();j++) {
          int p = lista[v][j].first;
          if(p == u && lista[v][j].second) {
            lista[v][j].second = 0;
            break;
          }
        }
        break;
      }
    }
    if(!f) result[id++] = u;
  }
  reverse(result, result + id);
}
