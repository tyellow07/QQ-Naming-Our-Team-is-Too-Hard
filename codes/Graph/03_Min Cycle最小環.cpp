// 無向圖最小環 (至少 3 個點), 點 0..n-1
// 稠密圖: Floyd, O(V^3)
// 邊權 >= 0, w[i][j] = 邊權, 沒邊放 INF, 重邊取 min
// 回傳環的邊權和, 沒有環回傳 INF
// 有向圖: d[i][i] 初始放 INF, 只跑 Floyd,
//         答案是最小的 d[i][i]
const long long INF = LLONG_MAX / 4;
long long minCycle(vector<vector<long long>> &w) {
  int n = w.size();
  long long ans = INF;
  vector<vector<long long>> d = w; // 最短路
  for (int k = 0; k < n; k++) {
    // 環上編號最大的點是 k, 兩個鄰居是 i, j
    // 這時 d[i][j] 只經過編號 < k 的點, 不會走到 k
    for (int i = 0; i < k; i++)
      for (int j = i + 1; j < k; j++)
        ans = min(ans, d[i][j] + w[i][k] + w[k][j]);
    // Floyd: 開放 k 當中繼點
    for (int i = 0; i < n; i++)
      for (int j = 0; j < n; j++)
        d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
  }
  return ans;
}
// 稀疏圖: 每個點跑 Dijkstra, O(VE log E)
// g[u] = {v, w}, 邊權 >= 0, 不能有自環
// 邊權全是 1: 換成 BFS, O(VE)
// 有向圖: 答案是最小的 d[u] + w (有邊 u -> s)
long long minCycleSparse(
    const vector<vector<pair<int, long long>>> &g) {
  int n = g.size();
  long long ans = INF;
  for (int s = 0; s < n; s++) {
    vector<long long> d(n, INF);
    vector<int> pa(n, -1); // 最短路樹上的父節點
    priority_queue<pair<long long, int>,
      vector<pair<long long, int>>, greater<>> pq;
    d[s] = 0; pq.push({0, s});
    while (!pq.empty()) {
      auto [du, u] = pq.top(); pq.pop();
      if (du != d[u]) continue;
      for (auto [v, w] : g[u])
        if (du + w < d[v]) {
          d[v] = du + w; pa[v] = u;
          pq.push({d[v], v});
        }
    }
    // 非樹邊 (u, v) 接上 s 到 u, v 的路就有環
    for (int u = 0; u < n; u++)
      for (auto [v, w] : g[u])
        if (d[u] < INF && pa[u] != v && pa[v] != u)
          ans = min(ans, d[u] + w + d[v]);
  }
  return ans;
}
