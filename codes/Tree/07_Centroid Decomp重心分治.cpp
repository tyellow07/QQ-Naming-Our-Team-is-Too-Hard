// 重心分治 O(n log n), 點 1..n, 重心樹高 O(log n)
// 重心樹: 刪掉重心 c, 剩下每塊的重心是 c 的兒子
// u 到 v 的路徑一定經過兩點在重心樹上的 LCA
// pa[c]: 重心樹的父親, dep[c]: 第幾層 (根是 0)
// dis[u][k]: u 到第 k 層重心祖先的距離
// 用法: init(n); addEdge(u, v, w); build();
// 例: mark(u) 標記 u, qry(u) = u 到標記點的距離和
struct CentDec {
  int pa[MXN], dep[MXN], sz[MXN], cnt[MXN];
  bool del[MXN];
  long long sum[MXN], up[MXN]; // 標記點到 c, pa[c]
  vector<pair<int, int>> g[MXN]; // {鄰點, 邊權}
  vector<long long> dis[MXN];
  void init(int n) {
    for (int i = 1; i <= n; i++) {
      g[i].clear(), dis[i].clear(), del[i] = 0;
      sum[i] = up[i] = cnt[i] = 0;
    }
  }
  void addEdge(int u, int v, int w) {
    g[u].push_back({v, w}), g[v].push_back({u, w});
  }
  int getSz(int u, int f) {
    sz[u] = 1;
    for (auto [v, w] : g[u])
      if (v != f && !del[v]) sz[u] += getSz(v, u);
    return sz[u];
  }
  int getCent(int u, int f, int tot) { // 過半就往下
    for (auto [v, w] : g[u])
      if (v != f && !del[v] && sz[v] * 2 > tot)
        return getCent(v, u, tot);
    return u;
  }
  void getDis(int u, int f, long long d) {
    dis[u].push_back(d);
    for (auto [v, w] : g[u])
      if (v != f && !del[v]) getDis(v, u, d + w);
  }
  void build(int u = 1, int p = 0) {
    int c = getCent(u, 0, getSz(u, 0));
    pa[c] = p, dep[c] = p ? dep[p] + 1 : 0;
    getDis(c, 0, 0);
    del[c] = true; // 刪掉 c, 剩下的每塊遞迴
    for (auto [v, w] : g[c])
      if (!del[v]) build(v, c);
  }
  void mark(int u) { // O(log n)
    for (int a = u; a; a = pa[a]) {
      sum[a] += dis[u][dep[a]], cnt[a]++;
      if (pa[a]) up[a] += dis[u][dep[a] - 1];
    }
  }
  long long qry(int u) { // O(log n)
    long long res = 0;
    for (int a = u; a; a = pa[a]) {
      res += sum[a] + cnt[a] * dis[u][dep[a]];
      if (pa[a]) // 這塊的點在 pa[a] 算過了, 扣掉
        res -= up[a] + cnt[a] * dis[u][dep[a] - 1];
    }
    return res;
  }
};
