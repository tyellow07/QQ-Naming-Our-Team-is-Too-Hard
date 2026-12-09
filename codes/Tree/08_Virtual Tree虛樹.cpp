// 虛樹: 關鍵點 + 兩兩的 lca (dfn, lca 用 HLD 的)
// 照 dfn 排序後, 相鄰兩點的 lca 就包含全部的 lca
auto virTree = [&](vector<int> key) { // O(k log n)
  auto cmp = [&](int a, int b) {
    return dfn[a] < dfn[b];
  };
  sort(key.begin(), key.end(), cmp);
  auto res = vector<int>(key.begin(), key.end());
  for (int i = 1; i < key.size(); ++i)
    res.push_back(lca(key[i - 1], key[i]));
  sort(res.begin(), res.end(), cmp);
  res.erase(unique(res.begin(), res.end()),
            res.end());
  return res; // 照 dfn 排序
};
// 詢問: ret = virTree(key)
for (int i = 1; i < ret.size(); ++i) {
  int LCA = lca(ret[i - 1], ret[i]);
  // LCA -> ret[i] 是虛樹的一條邊
  query(LCA, ret[i]);
  // query: 路徑詢問, 會全部算到
}