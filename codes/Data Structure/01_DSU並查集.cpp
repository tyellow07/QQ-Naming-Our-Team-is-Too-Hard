struct DSU { // find, merge 均攤近似 O(1)
  vector<int> f, sz;
  void init(int n) {
    f.resize(n), sz.resize(n);
    for (int i = 0; i < n; i++) f[i] = i, sz[i] = 1;
  }
  int find(int x) {
    if (x == f[x]) return x;
    return f[x] = find(f[x]);
  }
  void merge(int x, int y) {
    x = find(x), y = find(y);
    if (x == y) return;
    if (sz[x] < sz[y]) swap(x, y);
    sz[x] += sz[y], f[y] = x;
  }
  bool same(int a, int b) {
    return (find(a) == find(b));
  }
};