// SCC: 點 0..n, bln[u] = u 所在 SCC 的編號
// bln 是拓撲序 (編號小的在前)
struct Scc {
  int n, nScc, vst[MXN], bln[MXN];
  vector<int> E[MXN], rE[MXN], vec;
  void init(int _n) {
    n = _n;
    for (int i = 0; i <= n; i++)
      E[i].clear(), rE[i].clear();
  }
  void addEdge(int u, int v) {
    E[u].push_back(v); rE[v].push_back(u);
  }
  void DFS(int u) {
    vst[u] = 1;
    for (auto v : E[u]) if (!vst[v]) DFS(v);
    vec.push_back(u);
  }
  void rDFS(int u) {
    vst[u] = 1; bln[u] = nScc;
    for (auto v : rE[u]) if (!vst[v]) rDFS(v);
  }
  void solve() {
    nScc = 0;
    vec.clear();
    fill(vst, vst + n + 1, 0);
    for (int i = 0; i <= n; i++)
      if (!vst[i]) DFS(i);
    reverse(vec.begin(), vec.end());
    fill(vst, vst + n + 1, 0);
    for (auto v : vec)
      if (!vst[v]) {
        rDFS(v); nScc++;
      }
  }
};