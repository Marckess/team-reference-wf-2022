vi kmp(const vi& num) {
	vi lps(num.size(), 0);
	for(int i=1,j=0;i<num.size();i++) {
		while(j && num[j] != num[i]) j = lps[j - 1];
		if(num[i] == num[j]) lps[i] = ++j;
		else lps[i] = 0;
	}
	return lps;
}
