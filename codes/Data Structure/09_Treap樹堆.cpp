// FHQ Treap (無旋), 節點 1..tot, 0 代表空
// 平衡樹 (依 key, 可重複):
//   insert, erase, rnk, kth, prv, nxt
// 序列 (依位置, 1-base):
//   pushBack, reverse, rangeAdd, rangeSum
// 兩種用法不要在同一棵樹混用, 操作期望 O(log n)
struct Treap {
  int ls[MXN], rs[MXN], sz[MXN], tot = 0, root = 0;
  unsigned pri[MXN];
  long long key[MXN], sum[MXN], lz[MXN];
  bool rv[MXN];
  mt19937 rng{(unsigned)chrono::steady_clock::now()
                  .time_since_epoch().count()};
  void init() { tot = root = 0; }
  int newNode(long long k) {
    int x = ++tot;
    ls[x] = rs[x] = 0; sz[x] = 1; pri[x] = rng();
    key[x] = sum[x] = k; lz[x] = 0; rv[x] = false;
    return x;
  }
  // 整棵子樹 +v, r: 是否反轉
  void apply(int x, long long v, bool r) {
    if (!x) return;
    key[x] += v; sum[x] += v * sz[x]; lz[x] += v;
    if (r) swap(ls[x], rs[x]), rv[x] ^= 1;
  }
  void push(int x) {
    if (lz[x] || rv[x]) {
      apply(ls[x], lz[x], rv[x]);
      apply(rs[x], lz[x], rv[x]);
      lz[x] = 0; rv[x] = false;
    }
  }
  void pull(int x) {
    sz[x] = sz[ls[x]] + sz[rs[x]] + 1;
    sum[x] = sum[ls[x]] + sum[rs[x]] + key[x];
  }
  int merge(int a, int b) { // a 整棵在 b 前面
    if (!a || !b) return a | b;
    if (pri[a] > pri[b]) {
      push(a); rs[a] = merge(rs[a], b); pull(a);
      return a;
    }
    push(b); ls[b] = merge(a, ls[b]); pull(b);
    return b;
  }
  // a: key <= k, b: key > k
  void split(int x, long long k, int &a, int &b) {
    if (!x) { a = b = 0; return; }
    push(x);
    if (key[x] <= k) a = x, split(rs[x], k, rs[x], b);
    else b = x, split(ls[x], k, a, ls[x]);
    pull(x);
  }
  // a: 前 k 個, b: 剩下的
  void splitSz(int x, int k, int &a, int &b) {
    if (!x) { a = b = 0; return; }
    push(x);
    if (sz[ls[x]] < k) {
      a = x;
      splitSz(rs[x], k - sz[ls[x]] - 1, rs[x], b);
    } else b = x, splitSz(ls[x], k, a, ls[x]);
    pull(x);
  }
  // ---- 平衡樹 ----
  void insert(long long k) {
    int a, b; split(root, k, a, b);
    root = merge(merge(a, newNode(k)), b);
  }
  void erase(long long k) { // 刪一個 k, 沒有就不動
    int a, b, c;
    split(root, k, a, c); split(a, k - 1, a, b);
    if (b) push(b), b = merge(ls[b], rs[b]);
    root = merge(merge(a, b), c);
  }
  int rnk(long long k) { // 嚴格小於 k 的個數
    int a, b; split(root, k - 1, a, b);
    int r = sz[a]; root = merge(a, b); return r;
  }
  long long kth(int k) { // 第 k 小 (1-base)
    int x = root;
    while (true) {
      push(x);
      if (k <= sz[ls[x]]) x = ls[x];
      else if (k == sz[ls[x]] + 1) return key[x];
      else k -= sz[ls[x]] + 1, x = rs[x];
    }
  }
  // < k 的最大值 / > k 的最小值 (要存在)
  long long prv(long long k) { return kth(rnk(k)); }
  long long nxt(long long k) {
    return kth(rnk(k + 1) + 1);
  }
  // ---- 序列 ----
  void pushBack(long long v) {
    root = merge(root, newNode(v));
  }
  template<class F> void range(int l, int r, F f) {
    int a, b, c; // b = [l, r]
    splitSz(root, r, a, c); splitSz(a, l - 1, a, b);
    f(b); root = merge(merge(a, b), c);
  }
  void reverse(int l, int r) {
    range(l, r, [&](int x) { apply(x, 0, true); });
  }
  void rangeAdd(int l, int r, long long v) {
    range(l, r, [&](int x) { apply(x, v, false); });
  }
  long long rangeSum(int l, int r) {
    long long s = 0;
    range(l, r, [&](int x) { s = sum[x]; });
    return s;
  }
  // 中序走訪 = 整個序列
  void dfs(int x, vector<long long> &out) {
    if (!x) return;
    push(x); dfs(ls[x], out);
    out.push_back(key[x]); dfs(rs[x], out);
  }
} tr;
