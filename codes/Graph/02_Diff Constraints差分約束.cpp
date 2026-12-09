// 需要上面的 SPFA, 變數 x_0..x_{n-1}, 原理見下面
// x_v - x_u <= w : add(u, v, w)
// x_v - x_u >= w : add(v, u, -w)
// x_v == x_u     : add(u, v, 0), add(v, u, 0)
// x_v <= c 這種: 多開變數 z 當 0, 解完每個減掉 x_z
// 有解時 x 是所有 x_i <= 0 的解裡每個都最大的
// 要 x_i >= 0 且最小: 每條改加 add(v, u, w), 解完取負
struct DiffConstraint {
  int n; SPFA sp;
  void init(int _n) {
    n = _n; sp.init(n + 1); // 點 n 是超級源點
    for (int i = 0; i < n; i++) sp.addEdge(n, i, 0);
  }
  void add(int u, int v, long long w) {
    sp.addEdge(u, v, w);
  }
  bool solve(vector<long long> &x) { // 無解回傳 false
    if (!sp.solve(n)) return false;
    x.assign(sp.dis.begin(), sp.dis.begin() + n);
    return true;
  }
};
