//gray code
int gray(int n){
	return n ^ (n >> 1);
}
//inverse gray code
int inv_gray(int g){
	int n = 0;
	while(g){
		n ^= g;
		g >>= 1;
	}
	return n;
}
