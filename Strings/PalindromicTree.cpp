string s;
int to[MX][SIG], par[MX], from[MX], suff[MX], slink[MX], dif[MX], len[MX];
int sz, last;
set<int> in[MX];
const int odd = 1, even = 2, blank = 3;
void go (int &u, int pos) {
    while (u != blank && s[pos - len[u] - 1] != s[pos])
        u = suff[u];
}
void add_char (int pos, int ind) {
    go(last, pos);
    int u = suff[last];
    go(u, pos);
    int c = s[pos] - 'a';
    if (!to[last][c]) {
        to[last][c] = sz;
        len[sz] = len[last] + 2;
        if (!to[u][c])
            assert(0);
        suff[sz] = to[u][c];
        par[sz] = last;
        from[sz] = c;
        // <begin DP>
        dif[sz] = len[sz] - len[suff[sz]];
        if (dif[sz] == dif[suff[sz]]) slink[sz] = slink[suff[sz]];
		else slink[sz] = suff[sz];
		// <end DP>
		sz++;
    }
    last = to[last][c];
    
    in[last].insert(ind);
}
void init () {
    sz = 4;
    forn (c, SIG)
        to[blank][c] = even;
    len[blank] = suff[blank] = inf;
    len[even] = 0, suff[even] = odd;
    len[odd] = -1, suff[odd] = blank;
    last = 2;
}
// <begin DP>
int dp[MX], acu[MX];
for (int i = 1; i <= s.size(); i++) {
	insert(s[i-1]-'a');
	
	for (int j = cur; j > 1; j = slink[j]) {
		acu[j] = dp[i - len[slink[j]] - dif[j]];
		if (dif[j] == dif[suff[j]])
			sum(acu[j], acu[suff[j]]);
		sum(dp[i], acu[j]);
	}
}
res = dp[n]
// <end DP>