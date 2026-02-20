lli M[MAXN][LOGMAXN],A[MAXN];
void pre(int n) {
  for(int i=0;i<n;i++) M[i][0] = A[i];
  for(int j=1;(1<<j)<=n;j++)
    for(int i=0;i+(1<<j)-1<n;i++)
      M[i][j]=min(M[i][j-1],M[i+(1<<(j-1))][j-1]);
}
lli query(int i,int j){
  if( i > j ) return 0;
  int k = logTable[j-i+1];
  return min(M[i][k],M[j-(1<<k)+1][k]);
}
