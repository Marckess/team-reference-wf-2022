typedef vector<int> vi;
typedef vector<bool> vb;
int inf = 1 << 30;
struct edge{
	int source, dest, cost;
	edge(): dest(0), cost(0){}
	edge(int source, int dest, int cost): source(source), dest(dest), cost(cost){}
};
struct graph{
	vector<vector<edge>> adjList;
	int V = 0;
	bool dir = false;
	graph(int n, bool dir): V(n), dir(dir), adjList(n){}
	void add(int source, int dest, int cost){
		adjList[source].emplace_back(source, dest, cost);
		if(!dir) adjList[dest].emplace_back(dest, source, cost);
	}
	pair<vb, vector<edge>> articulationBridges(){
		vi low(V), label(V);
		vb points(V);
		vector<edge> bridges;
		int time = 0;
		function<int(int, int)> dfs = [&](int u, int p){
			label[u] = low[u] = ++time;
			int hijos = 0, ret = 0;
			for(edge & current : adjList[u]){
				int v = current.dest;
				if(v == p && !ret++) continue;
				if(!label[v]){
					++hijos;
					dfs(v, u);
					if(label[u] <= low[v])
						points[u] = true;
					if(label[u] < low[v])
						bridges.push_back(current);
					low[u] = min(low[u], low[v]);
				}
				low[u] = min(low[u], label[v]);
			}
			return hijos;
		};
		for(int u = 0; u < V; ++u)
			if(!label[u])
				points[u] = dfs(u, -1) > 1;
		return make_pair(points, bridges);
	}
};
