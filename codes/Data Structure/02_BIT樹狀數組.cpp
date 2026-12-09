struct fenwick { // add, qry, find 都是 O(log n)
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
  // 倍增法二分搜: 最小的 p 使 qry(p) >= k (值要非負)
  int find(int k) {
    int sum = 0, pos = 0;
    for (int i = __lg(n); i >= 0; i--) {
      if (pos + (1 << i) < n &&
          sum + v[pos + (1 << i)] < k) {
        sum += v[pos + (1 << i)];
        pos += (1 << i);
      }
    }
    return pos;
  }
};