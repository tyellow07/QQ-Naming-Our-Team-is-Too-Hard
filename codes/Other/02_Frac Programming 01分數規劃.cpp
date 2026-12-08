// 選 k 個使 sum(a) / sum(b) 最大 (b > 0)
// 二分答案 x: sum(a - x * b) 能 >= 0 則答案 >= x
// 其他題目換掉 check (例: MST, 負環)
double fracProg(vector<double> a, vector<double> b,
                int k) {
  int n = a.size();
  auto check = [&](double x) {
    vector<double> c(n);
    for (int i = 0; i < n; i++)
      c[i] = a[i] - x * b[i];
    sort(c.rbegin(), c.rend());
    double s = 0;
    for (int i = 0; i < k; i++) s += c[i];
    return s >= 0;
  };
  double l = -1e9, r = 1e9; // 答案範圍
  for (int it = 0; it < 100; it++) {
    double m = (l + r) / 2;
    if (check(m)) l = m;
    else r = m;
  }
  return l;
}
