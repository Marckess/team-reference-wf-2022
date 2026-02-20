int k;
string cad;
int lps[MAXN], A[MAXN][MAXN], F[MAXN][MAXN], R[MAXN][MAXN];
void FSMachine() { // O(|alphabet| * |S|)
  LPS();
  A[0][cad[0] - 'a'] = 1;
  for(int i=1;i<cad.size();i++)
  forn(c, 2) {
    if(cad[i] == c + 'a') A[i][c] = i + 1;
    else A[i][c] = A[ lps[i - 1] ][c];
  }
}
// Build Automata to check how many string are in the k-th fibonacci string.
// F[0] = "", F[1] = "a", F[2] = "b", F[n] = F[n - 2] + F[n - 1]
int FSAutomata() { // O(k * |S|)
  for(int j=0;j<=k;j++)
  forn(i, cad.size()) {
    if(j == 0) F[j][i] = i;
    else if(j == 1) {
      F[j][i] = A[i][0];
      R[j][i] = (F[j][i] + 1) == cad.size();
    }
    else if(j == 2) {
      F[j][i] = A[i][1];
      R[j][i] = (F[j][i] + 1) == cad.size();
    }
    else {
      int x = F[j - 2][i];
      F[j][i] = F[j - 1][x];
      R[j][i] = (R[j - 2][i] + R[j - 1][x]) % mod;
    }
  }
  return R[k][0];
}
