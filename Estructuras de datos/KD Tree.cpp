const ll inf = numeric_limits<ll>::max();
const int dim = 2;
struct Point {
  ll x[dim];
  ll & operator [] (int i) { return x[i]; }
};
typedef vector<Point> vp;
ll dist (Point &a, Point &b) {
  ll d = 0;
  for (int i = 0; i < dim; i++)
  	d += (a[i] - b[i]) * (a[i] - b[i]);
  return d ? d : inf; //Si necesita devolver un punto distinto al buscado
  //return d; //Si esta permitido devolver el mismo punto
}
void build (vp &p, int i, int j, int lvl) {
  if (i >= j) return;
  int m = (i+j)/2;
  int cur = lvl % dim;
  nth_element (p.begin()+i, p.begin()+m, p.begin()+j+1, [&] (Point &a, Point &b) {
  	return a[cur] < b[cur];
  });
  build(p, i, m-1, lvl+1);
  build(p, m+1, j, lvl+1);
}
ll find_closest (vp &p, Point &x, int i, int j, int lvl) {
  if (i == j) return dist(x, p[i]); if (i > j) return inf;
  int m = (i+j)/2; int cur = lvl % dim; ll res;
  if (x[cur] < p[m][cur]) {
  	res = find_closest(p, x, i, m-1, lvl+1);
  	if (res > (x[cur] - p[m][cur]) * (x[cur] - p[m][cur]))
  		res = min(res, find_closest(p, x, m+1, j, lvl+1));
  } else {
  	res = find_closest(p, x, m+1, j, lvl+1);
  	if (res > (x[cur] - p[m][cur]) * (x[cur] - p[m][cur]))
  		res = min(res, find_closest(p, x, i, m-1, lvl+1));
  }
  return min(res, dist(x, p[m]));
}
