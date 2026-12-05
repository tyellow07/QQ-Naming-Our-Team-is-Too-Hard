// 區間最小值, 建表 O(nlogn), 查詢 O(1), 0-base
struct SparseTable {
  vector<vector<int>> st;
  void build(const vector<int> &a) { // a 不能是空的
    int n = a.size(), K = __lg(n) + 1;
    st.assign(K, vector<int>(n));
    st[0] = a;
    for (int k = 1; k < K; k++)
      for (int i = 0; i + (1 << k) <= n; i++)
        st[k][i] = min(st[k - 1][i],
                       st[k - 1][i + (1 << (k - 1))]);
  }
  int query(int l, int r) { // [l, r]
    int k = __lg(r - l + 1);
    return min(st[k][l], st[k][r - (1 << k) + 1]);
  }
};
