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
  // BIT 上二分: f(qry(p)) 隨 p 要是 true...true false...false
  // 回傳最大的 p 使 f(qry(p)) 為 true, 都不成立回傳 -1
  // 例: 最大的 p 使 qry(p) <= k: search([&](int s) { return s <= k; })
  template<class F> int search(F f) {
    int x = 0, s = 0;
    for (int i = 1 << __lg(n); i; i >>= 1)
      if (x + i < n && f(s + v[x + i])) x += i, s += v[x];
    return x - 1;
  }
  int kth(int k) { // 最小的 p 使 qry(p) >= k (值要非負)
    return search([&](int s) { return s < k; }) + 1;
  }
};