/* Need:
	P (Point Structre)
	cross
	dist
	dist2 (dist^2)
*/

P perp() const { return P(-y, x); } // rotates +90 degrees Struct member

/*
* The circumcirle of a triangle is the circle intersecting all three vertices.
* ccRadius returns the radius of the circle going through points A, B and C and
* ccCenter returns the center of the same circle.
*/
typedef Point<double> P;
double ccRadius(const P& A, const P& B, const P& C) {
	return (B-A).dist()*(C-B).dist()*(A-C).dist()/
			abs((B-A).cross(C-A))/2;
}
P ccCenter(const P& A, const P& B, const P& C) {
	P b = C-A, c = B-A;
	return A + (b*c.dist2()-c*b.dist2()).perp()/b.cross(c)/2;
}

/**
 * Description: Computes the minimum circle that encloses a set of points.
 * Time: expected O(n)
 * Status: fuzz-tested
 */
pair<double, P> mec2(vector<P>& S, P a, P b, int n) {
	double hi = INFINITY, lo = -hi;
	rep(i,0,n) {
		auto si = (b-a).cross(S[i]-a);
		if (si == 0) continue;
		P m = ccCenter(a, b, S[i]);
		auto cr = (b-a).cross(m-a);
		if (si < 0) hi = min(hi, cr);
		else lo = max(lo, cr);
	}
	double v = (0 < lo ? lo : hi < 0 ? hi : 0);
	P c = (a + b) / 2 + (b - a).perp() * v / (b - a).dist2();
	return {(a - c).dist2(), c};
}

pair<double, P> mec(vector<P>& S, P a, int n) {
	random_shuffle(S.begin(), S.begin() + n);
	P b = S[0], c = (a + b) / 2;
	double r = (a - c).dist2();
	rep(i,1,n) if ((S[i] - c).dist2() > r * (1 + 1e-8)) {
		tie(r,c) = (n == sz(S) ?
			mec(S, S[i], i) : mec2(S, a, S[i], i));
	}
	return {r, c};
}

pair<double, P> enclosingCircle(vector<P> S) {
	assert(!S.empty()); auto r = mec(S, S[0], sz(S));
	return {sqrt(r.first), r.second};
}