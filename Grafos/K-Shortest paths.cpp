// Complejidad: O((m + k) * log(n))
struct Node {
	ii val;
	Node *izq, *der;
	
	Node () : val(ii(0, 0)), izq(0), der(0) {}
	Node (const ii &val) : val(val), izq(0), der(0) {}
	Node (Node *t) { *this = *t; }
};
const int MX = 250005;
int n, k;
ll a[MX], dis[MX], p[MX], vis[MX];
vi q;
vii adj[MX];
Node *pq[MX];
Node * merge (Node *a, Node *b) {
	if (!a) return b;
	if (!b) return a;
	if (a->val > b->val) swap(a, b);
	Node *nt = new Node(a);
	if (rand() % 2) nt->der = merge(nt->der, b);
	else nt->izq = merge(nt->izq, b);
	return nt;
}
Node * pop (Node * a) { return merge(a->izq, a->der); }
void dij (int s) {
	memset(dis, -1, sizeof(dis));
	dis[s] = 0;
	priority_queue<ii, vii, greater<ii>> pq;
	pq.emplace(0, s);
	while (pq.size()) {
		int u = pq.top().se;
		ll d = pq.top().fi;
		pq.pop();
		if (dis[u] < d) continue;
		for (ii &v : adj[u]) {
			ll w = d + v.se;
			if (dis[v.fi] == -1 || dis[v.fi] > w) {
				dis[v.fi] = w;
				p[v.fi] = u;
				pq.emplace(w, v.fi);
			}
		}
	}
}
void dfs (int u) {
	vis[u] = 1;
	for (ii &v : adj[u])
		if (!vis[v.fi])
			dfs(v.fi);
	q.pb(u);
}
// Nodos indexados en cero
typedef pair<ll, Node*> tin;
vi klp (int s, int t, int k) {
	dij(s);
	dfs(s);
	reverse(all(q));
	for (int u : q) {
		for (ii &v : adj[u])
			if (p[v.fi] == u)
				pq[v.fi] = merge(pq[v.fi], pq[u]);
			else {
				Node *nt = new Node(ii(dis[u] + v.se - dis[v.fi], u));
				pq[v.fi] = merge(pq[v.fi], nt);
			}
	}
	vi res = {dis[t]};
	k--;
	priority_queue<tin, vector<tin>, greater<tin>> hp;
	if (pq[t]) hp.emplace(dis[t] + pq[t]->val.fi, pq[t]);
	while (k && hp.size()) {
		ll d = hp.top().fi;
		Node *t = hp.top().se;
		hp.pop();
		res.pb(d);
		k--;
		int v = t->val.se;
		if (pq[v]) hp.emplace(d + pq[v]->val.fi, pq[v]);
		d -= t->val.fi;
		t = pop(t);
		if (t) hp.emplace(d + t->val.fi, t);
	}
	while (k--) res.pb(-1);
	return res;
}
