// 解 n 條方程式 n 個未知數的一次方程組, O(n^3)
// a[i][0..n-1] 是第 i 條的係數, a[i][n] 是等號右邊
// 有唯一解回傳 true, 解 x_i = a[i][n]
// 沒有唯一解 (無解或無限多解) 回傳 false
// 模質數: 除法改乘反元素, 主元找不是 0 的就好
bool gauss(vector<vector<double>> &a) {
  int n = a.size();
  for (int i = 0; i < n; i++) {
    // 找 x_i 係數絕對值最大的方程式, 換到第 i 條
    int p = i;
    for (int j = i; j < n; j++)
      if (abs(a[j][i]) > abs(a[p][i])) p = j;
    if (abs(a[p][i]) < 1e-9) return false;
    swap(a[i], a[p]);
    // 第 i 條除以 x_i 的係數, 讓 x_i 的係數變 1
    double d = a[i][i];
    for (int k = i; k <= n; k++) a[i][k] /= d;
    // 用第 i 條把其他方程式的 x_i 消掉
    for (int j = 0; j < n; j++) {
      if (j == i) continue;
      double c = a[j][i];
      for (int k = i; k <= n; k++)
        a[j][k] -= c * a[i][k];
    }
  }
  return true;
}
