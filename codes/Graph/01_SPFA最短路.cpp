// 單源最短路, 可有負邊, 最壞 O(VE), 點 0..n-1
// solve 回傳 false 代表從 s 走得到負環
// 整張圖找負環: 加超級源點連到所有點, 邊權 0
struct SPFA {
  static constexpr long long INF = LLONG_MAX / 4;
  int n;
  vector<vector<pair<int, long long>>> g;
  vector<long long> dis; // 走不到是 INF
  vector<int> cnt;       // 目前最短路用了幾條邊
  vector<bool> inq;
  void init(int _n) { n = _n; g.assign(n, {}); }
  void addEdge(int u, int v, long long w) {
    g[u].push_back({v, w});
  }
  bool solve(int s) {
    dis.assign(n, INF); cnt.assign(n, 0);
    inq.assign(n, false);
    queue<int> q; q.push(s);
    dis[s] = 0; inq[s] = true;
    while (!q.empty()) {
      int u = q.front(); q.pop(); inq[u] = false;
      for (auto [v, w] : g[u]) {
        if (dis[u] + w >= dis[v]) continue;
        dis[v] = dis[u] + w; cnt[v] = cnt[u] + 1;
        if (cnt[v] >= n) return false; // 有負環
        if (!inq[v]) q.push(v), inq[v] = true;
      }
    }
    return true;
  }
};
