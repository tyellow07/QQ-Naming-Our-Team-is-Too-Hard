// LIS O(nlogn), 回傳一組最長嚴格遞增子序列 (長度 = size)
// 非嚴格遞增 (可相等) 把 lower_bound 改成 upper_bound
vector<int> LIS(const vector<int> &a) {
  int n = a.size();
  vector<int> d, id, pre(n, -1); // d[k]: 長度 k+1 的最小結尾, id[k]: 它的位置
  for (int i = 0; i < n; i++) {
    int k = lower_bound(d.begin(), d.end(), a[i]) - d.begin();
    if (k == (int)d.size()) d.push_back(a[i]), id.push_back(i);
    else d[k] = a[i], id[k] = i;
    pre[i] = k ? id[k - 1] : -1;
  }
  vector<int> res;
  for (int i = id.empty() ? -1 : id.back(); i != -1; i = pre[i]) res.push_back(a[i]);
  reverse(res.begin(), res.end());
  return res;
}
