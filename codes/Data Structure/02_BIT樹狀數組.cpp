struct fenwick {
  #define lowbit(x) (x & -x)
  int n;
  vector<int> v;
  fenwick(int _n) : n(_n + 1), v(_n + 2) {}
  void add(int x, int u) {
    ++x;
    for (; x < n; x += lowbit(x)) v[x] += u;
  }
  int qry(int x) {
    ++x; int ret = 0;
    for (; x; x -= lowbit(x)) ret += v[x];
    return ret;
  }
  int qry(int l, int r) {
    return qry(r) - qry(l - 1);
  }
  // BIT 上二分: 最小的 p 使 qry(p) >= k (值要非負)
  int kth(int k) {
    int x = 0;
    for (int i = 1 << __lg(n); i; i >>= 1)
      if (x + i < n && v[x + i] < k) x += i, k -= v[x];
    return x;
  }
};