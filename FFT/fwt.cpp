/* n debe ser potencia de dos */
const int OR = 0, AND = 1, XOR = 2;
void fwt (int *a, int n, int op, int f = 0) { //f := inversion, inv2 := inv mul de 2
   for (int len = 2; len <= n; len *= 2)
      for (int k = 0; k < n; k += len)
         for (int i = k, j = k + len / 2; j < k + len; i++, j++)
            if (f) {
		if (op == OR) a[j] = (a[j] - a[i] + mod) % mod;
		else if (op == AND) a[i] = (a[i] - a[j] + mod) % mod;
		else {
		   int x = a[i], y = a[j];
		   a[i] = ll(x + y) * inv2 % mod;
		   a[j] = ll(x - y + mod) * inv2 % mod;
		}
	     } else {
		if (op == OR) a[j] = (a[i] + a[j]) % mod;
		else if (op == AND) a[i] = (a[i] + a[j]) % mod;
		else {
		   int x = a[i], y = a[j];
		   a[i] = (x + y) % mod;
		   a[j] = (x - y + mod) % mod;
		}
	     }
}
