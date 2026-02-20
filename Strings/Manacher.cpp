// Manacher's Algorithm: longest palindrome in string.
string addsymbol(const string& s) {
  string res = "^#";
  for (int i = 0; i < (int) s.size(); i++) {
    res.push_back(s[i]);
    res.push_back('#');
  }
  res += "$";
  return res;
}
string Manacher(const string& s) { // O(n)
  if (s.empty()) return s;
  string ns = addsymbol(s);
  int mx, id;
  int len = ns.length();
  vector<int> p(len, 0);
  mx = id = 0;
  for (int i = 1; i < len-1; i++) {
    if(i < mx)
      p[i] = min(p[id - (i-id)], mx - i);
    else
      p[i] = 0;
    while (ns[i + p[i] + 1] == ns[i - p[i] - 1])
      p[i]++;
    if(p[i] + i > mx) {
      mx = p[i] + i;
      id = i;
    }
  }
  mx = id = 0;
  for (int i = 1; i < len-1; i++)
    if(p[i] > mx) {
      mx = p[i];
      id = i;
    }
  int left = (id - p[id]) / 2;
  return s.substr(left, p[id]);
}
