int n, k, a[4002][4002], x, mem[805][4002], mej[805][4002];

int dp (int i, int l, int r, int k) {
	int &est = mem[k][i] = 1e9, &ind = mej[k][i];
	for (int h = l; h <= min(r, i); h++) {
		int act = mem[k-1][h-1] + a[i][i] - a[i][h-1] - a[h-1][i] + a[h-1][h-1];
		if (act < est) est = act, ind = h;
	}
	return est;
}
void obtRes (int i, int j, int l, int r, int k) {
	if (i > j) return;
	int m = (i + j) / 2;
	dp (m, l, r, k);
	obtRes (i, m-1, l, mej[k][m], k);
	obtRes (m+1, j, mej[k][m], r, k);
}
main:
   //Lectura de n, k, y a[][]
   forab(i,1,n) mem[1][i] = a[i][i];
   forab(j,2,k) obtRes(1, n, 1, n, j);
   printf("%d\n", mem[k][n] / 2)
