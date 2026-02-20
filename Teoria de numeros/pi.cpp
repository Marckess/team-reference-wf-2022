#include <bits/stdc++.h>
using namespace std;
using lli = __int128_t;

const lli Mod = 1e9 + 7;

template<typename T>
struct SumPrimePi{
	int v, k;
	lli n;
	vector<T> lo, hi;
	vector<int> primes;

	SumPrimePi(lli n, int k = 0): n(n), v(sqrt(n)), k(k){
		lo.resize(v+2), hi.resize(v+2);
	}

	T power(T a, lli b){
		T ans = 1;
		while(b){
			if(b & 1) ans *= a;
			b >>= 1;
			a *= a;
		}
		return ans;
	}

	T powerSum(T n, int k){
		if(k == 0) return n;
		if(k == 1) return n * (n + 1) / 2;
		return 0;
	}

	void build(){
		lli p, q, j, end, i, d;
		T temp;
		for(p = 1; p <= v; p++){
			lo[p] = powerSum(p, k) - 1;
			hi[p] = powerSum(n/p, k) - 1;
		}
		for(p = 2; p <= v; p++){
			T pk = power(p, k);
			if(lo[p] == lo[p-1]) continue;
			primes.push_back(p);
			temp = lo[p-1];
			q = p * p;
			end = (v <= n/q) ? v : n/q;
			for(i = 1; i <= end; ++i){
				d = i * p;
				if(d <= v)
					hi[i] -= (hi[d] - temp) * pk;
				else
					hi[i] -= (lo[n/d] - temp) * pk;
			}
			for(i = v; i >= q; i--){
				lo[i] -= (lo[i/p] - temp) * pk;
			}
		}
	}

	T get(lli i) const{
		if(i <= v) return lo[i];
		else return hi[n/i];
	}
};

// prefix sum of general multiplicative function f(n) such that f(p^e)=g(p,e)
// runs in O(n^(3/4)) with SumPrimePi precalculated
template<typename T>
T F_sum(const SumPrimePi<T> & pi, function<T(lli, int)> g, function<T(lli)> G, lli n, int idx = 0){
	// initialize ans with sum of g(p, 1) for primes p such that primes[idx] <= p <= n
	int lo = idx ? pi.primes[idx-1] : 0;
	T ans = G(n) - G(lo);
	if(idx == 0) ans++;
	for(int i = idx; i < pi.primes.size(); ++i){
		lli p = pi.primes[i];
		if(p * p > n) break;
		int e = 1;
		lli curr = n / p;
		while(curr >= p){
			ans += g(p, e) * F_sum(pi, g, G, curr, i+1) + g(p, e+1);
			curr /= p;
			++e;
		}
	}
	return ans;
}

auto sieve(int n){
	vector<int> primes;
	vector<bool> is(n+1, true);
	for(int i = 2; i <= n; ++i){
		if(is[i]) primes.push_back(i);
		for(int p : primes){
			int d = i*p;
			if(d > n) break;
			is[d] = false;
			if(i % p == 0) break;
		}
	}
	return primes;
}

const auto primes = sieve(1e7);

// prefix sum of multiplicative function f(n) such that f(p^e)=g(p,e)
// let u(n) be a multiplicative function such that u(p^a)=[f(p)]^a
// if sum of u(n) for 1<=i<=n can be calculated in O(1), then F(n) can be calculated in O(sqrt(n))
// needs primes precalculated up to sqrt(n)
template<typename T>
T F(function<T(lli, int)> g, function<T(lli)> U, lli n, int idx = 0){
	T ans = U(n); // sum of u(n) for 1<=i<=n
	for(int i = idx; i < primes.size(); ++i){
		lli p = primes[i];
		lli curr = n / (p * p);
		if(curr == 0) break;
		int e = 2;
		while(curr >= 1){
			ans += (g(p, e) - g(p, 1) * g(p, e - 1)) * F(g, U, curr, i+1);
			curr /= p;
			++e;
		}
	}
	return ans;
}

lli power(lli a, lli b){
	lli ans = 1;
	while(b){
		if(b & 1) ans *= a;
		b >>= 1;
		a *= a;
	}
	return ans;
}

ostream &operator<<(ostream &os, const __int128 & value){
	char buffer[64];
	char *pos = end(buffer) - 1;
	*pos = '\0';
	__int128 tmp = value < 0 ? -value : value;
	do{
		--pos;
		*pos = tmp % 10 + '0';
		tmp /= 10;
	}while(tmp != 0);
	if(value < 0){
		--pos;
		*pos = '-';
	}
	return os << pos;
}

int main(){
	int64_t n;
	int k;
	cin >> n >> k;
	clock_t start = clock();
	SumPrimePi<lli> pi(n, k);
	pi.build();
	lli ans = pi.get(n);
	clock_t end = clock();
	cout << "pi(" << n << ") = " << ans << "\n" << (double)(end - start) / (double)CLOCKS_PER_SEC << "s\n";

	start = clock();
	ans = F_sum<lli>(pi, [&](lli p, int a){return power(p, 2*(a/2));}, [&](lli n){return pi.get(n);}, n);
	end = clock();
	cout << "F(" << n << ") = " << ans << "\n" << (double)(end - start) / (double)CLOCKS_PER_SEC << "s\n";

	start = clock();
	ans = F<lli>([&](lli p, int a){return power(p, 2*(a/2));}, [&](lli n){return n;}, n);
	end = clock();
	cout << "F(" << n << ") = " << ans << "\n" << (double)(end - start) / (double)CLOCKS_PER_SEC << "s\n";

	return 0;
}