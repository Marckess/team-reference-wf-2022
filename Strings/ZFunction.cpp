vector<int> Z(const string& cad) { // O(n)
  vector<int> z(cad.size(), 0);
  int l=0,r=0, n = cad.size();
  for(int i=1;i<n;i++) {
    if(i <= r)
      z[i] = min(z[i - l], r - i + 1);
    while(z[i] + i < n && cad[ z[i] + i ] == cad[z[i]])
      z[i]++;
    if(r < i + z[i] - 1)
      l = i, r = i + z[i] - 1;
  }
  return z;
}
