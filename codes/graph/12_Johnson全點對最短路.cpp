// 全點對最短路, 可有負邊, O(VE log E), 點 0..n-1
// 需要上面的 SPFA, 有負環回傳 false
// d[u][v] == INF 代表走不到
struct Johnson {
  static constexpr long long INF = LLONG_MAX / 4;
  struct E { int u, v; long long w; };
  int n; vector<E> es;
  vector<vector<long long>> d;
  void init(int _n) { n = _n; es.clear(); }
  void addEdge(int u, int v, long long w) {
    es.push_back({u, v, w});
  }
  bool solve() {
    SPFA sp; sp.init(n + 1); // 點 n 是超級源點
    for (int i = 0; i < n; i++) sp.addEdge(n, i, 0);
    for (auto &e : es) sp.addEdge(e.u, e.v, e.w);
    if (!sp.solve(n)) return false;
    vector<long long> h = sp.dis; // 勢能
    // 新邊權 w + h[u] - h[v] >= 0, 可以跑 Dijkstra
    vector<vector<pair<int, long long>>> g(n);
    for (auto &e : es)
      g[e.u].push_back({e.v, e.w + h[e.u] - h[e.v]});
    d.assign(n, vector<long long>(n, INF));
    for (int s = 0; s < n; s++) {
      vector<long long> &ds = d[s];
      priority_queue<pair<long long, int>,
        vector<pair<long long, int>>, greater<>> pq;
      ds[s] = 0; pq.push({0, s});
      while (!pq.empty()) {
        auto [du, u] = pq.top(); pq.pop();
        if (du != ds[u]) continue;
        for (auto [v, w] : g[u])
          if (du + w < ds[v])
            ds[v] = du + w, pq.push({ds[v], v});
      }
      for (int v = 0; v < n; v++) // 換回原本的邊權
        if (ds[v] < INF) ds[v] += h[v] - h[s];
    }
    return true;
  }
};
