// 最小生成樹 O(ElogV), 點 0..n-1, 不連通回傳 -1
struct Edge { int u, v, w; };
int fa[MXN];
int find(int x) {
  return fa[x] == x ? x : fa[x] = find(fa[x]);
}
long long boruvka(int n, const vector<Edge> &E) {
  for (int i = 0; i < n; i++) fa[i] = i;
  long long res = 0; int comp = n;
  // 邊 i 比 j 好? 權重相同比編號, 避免成環
  auto better = [&](int i, int j) {
    return j == -1 || E[i].w < E[j].w ||
           (E[i].w == E[j].w && i < j);
  };
  while (comp > 1) {
    vector<int> best(n, -1); // 每塊連出去最小的邊
    for (int i = 0; i < (int)E.size(); i++) {
      int a = find(E[i].u), b = find(E[i].v);
      if (a == b) continue;
      if (better(i, best[a])) best[a] = i;
      if (better(i, best[b])) best[b] = i;
    }
    bool merged = false;
    for (int c = 0; c < n; c++) {
      if (best[c] == -1) continue;
      Edge e = E[best[c]];
      int a = find(e.u), b = find(e.v);
      if (a == b) continue;
      fa[a] = b; res += e.w; comp--; merged = true;
    }
    if (!merged) return -1;
  }
  return res;
}
