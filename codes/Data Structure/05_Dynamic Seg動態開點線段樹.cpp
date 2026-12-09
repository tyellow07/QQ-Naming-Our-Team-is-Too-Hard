// 值域 [L, R] 很大時用, MXN 是操作次數, 要開全域
// 多筆測資: cnt = root = 0, 操作 O(log(R - L))
struct DynSeg {
  int lc[MXN * 32], rc[MXN * 32], cnt = 0, root = 0;
  long long sum[MXN * 32];
  int L = 0, R = 1e9;
  void upd(int &x, int l, int r, int p, long long v) {
    if (!x) x = ++cnt, lc[x] = rc[x] = 0, sum[x] = 0;
    sum[x] += v;
    if (l == r) return;
    int m = (l + r) >> 1;
    if (p <= m) upd(lc[x], l, m, p, v);
    else upd(rc[x], m + 1, r, p, v);
  }
  long long qry(int x, int l, int r, int ql, int qr) {
    if (!x || qr < l || r < ql) return 0;
    if (ql <= l && r <= qr) return sum[x];
    int m = (l + r) >> 1;
    return qry(lc[x], l, m, ql, qr) +
           qry(rc[x], m + 1, r, ql, qr);
  }
  void add(int p, long long v) {
    upd(root, L, R, p, v);
  }
  long long qry(int l, int r) {
    return qry(root, L, R, l, r);
  }
};
