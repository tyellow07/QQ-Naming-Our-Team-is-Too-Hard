// Delaunay 三角剖分, 分治 O(n log n)
// 每個三角形的外接圓內 (嚴格) 都沒有其他點
// 整數座標 |x|, |y| <= 1e9, 點不能重複
typedef pt<long long> PtL;
// d 在 a, b, c (逆時針) 的外接圓內 1, 圓上 0, 外面 -1
int inCircle(PtL a, PtL b, PtL c, PtL d) {
  PtL p[3] = {a, b, c};
  __int128 det = 0;
  for (int i = 0; i < 3; i++) {
    PtL u = p[(i + 1) % 3] - d;
    PtL v = p[(i + 2) % 3] - d;
    det += (__int128)(abs2(p[i]) - abs2(d)) * (u ^ v);
  }
  return (det > 0) - (det < 0);
}
// 線段 ab, cd 嚴格相交 (交點不是端點)
bool strictInter(PtL a, PtL b, PtL c, PtL d) {
  __int128 x = ori(a, b, c), y = ori(c, d, a);
  x *= ori(a, b, d), y *= ori(c, d, b);
  return x < 0 && y < 0;
}
struct Delaunay {
  struct Edge {
    int id;
    list<Edge>::iterator twin;
  };
  int n;
  vector<int> oidx; // 排序後第 i 個點的原編號
  vector<PtL> p;    // 排序後的點
  vector<list<Edge>> head; // 鄰居 (排序後的編號)
  Delaunay(const vector<PtL> &P)
      : n(P.size()), oidx(n), head(n) {
    iota(oidx.begin(), oidx.end(), 0);
    sort(oidx.begin(), oidx.end(),
         [&](int a, int b) { return P[a] < P[b]; });
    for (int i : oidx) p.push_back(P[i]);
    if (n) divide(0, n - 1);
  }
  // 鄰居 (原本的編號); 歐幾里得 MST 只會用到這些邊
  // 三角形: u 的鄰居依極角排序, 相鄰的 v, w 如果
  // ori(u, v, w) > 0, uvw 就是一個三角形
  vector<vector<int>> graph() {
    vector<vector<int>> g(n);
    for (int i = 0; i < n; i++)
      for (auto &e : head[i])
        g[oidx[i]].push_back(oidx[e.id]);
    return g;
  }
  void addEdge(int u, int v) {
    head[u].push_front({v, {}});
    head[v].push_front({u, {}});
    head[u].begin()->twin = head[v].begin();
    head[v].begin()->twin = head[u].begin();
  }
  void divide(int l, int r) {
    if (l == r) return;
    if (l + 1 == r) return addEdge(l, l + 1);
    int mid = (l + r) / 2, nw[2] = {l, r};
    divide(l, mid), divide(mid + 1, r);
    auto go = [&](int t) { // 往下移, 找下公切線
      PtL a = p[nw[0]], b = p[nw[1]];
      for (auto &e : head[nw[t]]) {
        PtL q = p[e.id], d = p[nw[t ^ 1]] - q;
        long long v = ori(b, a, q);
        bool cl = abs2(d) < abs2(b - a); // 共線取近的
        if (v > 0 || (v == 0 && cl))
          return nw[t] = e.id, true;
      }
      return false;
    };
    while (go(0) || go(1));
    addEdge(nw[0], nw[1]);
    while (true) { // 從下公切線往上合併
      PtL a = p[nw[0]], b = p[nw[1]];
      int ch = -1, sd = 0;
      for (int t = 0; t < 2; t++)
        for (auto &e : head[nw[t]]) {
          PtL q = p[e.id];
          if (ori(a, b, q) <= 0) continue;
          if (ch < 0 || inCircle(a, b, p[ch], q) > 0)
            ch = e.id, sd = t;
        }
      if (ch < 0) break; // 到上公切線了
      auto &H = head[nw[sd]];
      PtL s = p[nw[sd]], o = p[nw[sd ^ 1]], c = p[ch];
      for (auto it = H.begin(); it != H.end();)
        if (strictInter(s, p[it->id], o, c)) {
          head[it->id].erase(it->twin);
          it = H.erase(it);
        } else it++;
      nw[sd] = ch, addEdge(nw[0], nw[1]);
    }
  }
};
// Voronoi: u 的區域 = HPI(VoronoiCell + 大框)
// g = graph(); 中點可能不是整數: 座標先全部乘 2,
// 或 HPI 改成 ld 版
vector<Line> VoronoiCell(const vector<PtL> &P,
    const vector<vector<int>> &g, int u) {
  vector<Line> res;
  Pt a(P[u].x, P[u].y);
  for (int v : g[u]) {
    Pt b(P[v].x, P[v].y), m = (a + b) / 2;
    res.push_back({m, m + rotate(b - a)});
  }
  return res;
}
