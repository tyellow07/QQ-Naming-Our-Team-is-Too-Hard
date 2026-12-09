// 需要上面的 Kosaraju (MXN > 2n), 變數 0..n-1
// 點 i 代表 i 為真, i + n 代表 i 為假
// 注意: 建邊和判斷跟結論的 2-SAT 筆記相反, 別混用
struct TwoSAT { // O(n + 子句數)
  int n; Scc scc; vector<bool> val;
  void init(int _n) { n = _n; scc.init(2 * n); }
  // (a 是 va) or (b 是 vb)
  void addClause(int a, bool va, int b, bool vb) {
    int x = va ? a : a + n, nx = va ? a + n : a;
    int y = vb ? b : b + n, ny = vb ? b + n : b;
    scc.addEdge(nx, y); // !x -> y
    scc.addEdge(ny, x); // !y -> x
  }
  bool solve() { // 有解回傳 true, 一組解在 val
    scc.solve(); val.assign(n, false);
    for (int i = 0; i < n; i++) {
      if (scc.bln[i] == scc.bln[i + n])
        return false;
      val[i] = scc.bln[i] > scc.bln[i + n];
    }
    return true;
  }
} sat;
