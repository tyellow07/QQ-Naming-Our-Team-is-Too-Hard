int t = 0;
vector<int> dep(n + 1), p(n + 1), sz(n + 1);
vector<int> dfn(n + 1), son(n + 1);
auto dfs = [&](auto &&self, int x, int f,
               int d = 0) -> void {
  ++sz[x], dep[x] = d, p[x] = f;
  for (auto u : E[x]) {
    if (u == f) continue;
    self(self, u, x, d + 1);
    sz[x] += sz[u];
    if (!son[x] || sz[u] > sz[son[x]]) son[x] = u;
  }
};
vector<int> top(n + 1);
auto dfsa = [&](auto &&self, int x, int f,
                int now) -> void {
  dfn[x] = ++t;
  top[x] = now;
  if (son[x]) self(self, son[x], x, now);
  for (auto u : E[x])
    if (u != f && u != son[x]) self(self, u, x, u);
};
dfs(dfs, 1, 1);
dfsa(dfsa, 1, 1, 1);
auto lca = [&](int x, int y) { // O(log n)
  while (top[x] != top[y]) {
    if (dep[top[x]] < dep[top[y]]) swap(x, y);
    x = p[top[x]];
  }
  return dep[x] < dep[y] ? x : y;
};
// 路徑 x-y 拆成 O(log n) 段 dfn 區間 [l, r]
auto path = [&](int x, int y) {
  vector<pair<int, int>> res;
  while (top[x] != top[y]) {
    if (dep[top[x]] < dep[top[y]]) swap(x, y);
    res.push_back({dfn[top[x]], dfn[x]});
    x = p[top[x]];
  }
  if (dep[x] > dep[y]) swap(x, y);
  res.push_back({dfn[x], dfn[y]});
  return res;
};
// 套線段樹 (Segment Tree, 1-base): 點 x 在 dfn[x]
// 有初始值: seg.arr[dfn[x]] = a[x]; seg.build();
segTree seg(n);
auto pathQry = [&](int x, int y) { // O(log^2 n)
  int s = 0;
  for (auto [l, r] : path(x, y)) s += seg.query(l, r);
  return s;
};
auto pathAdd = [&](int x, int y, int v) {
  for (auto [l, r] : path(x, y)) seg.update(l, r, v);
};
auto subQry = [&](int x) {
  return seg.query(dfn[x], dfn[x] + sz[x] - 1);
};