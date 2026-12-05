// 解 A x = b, n 條方程式 m 個未知數, O(n^2 m)
// a[i] = {A[i][0], ..., A[i][m - 1], b[i]}
// 無解回傳 -1; 有解回傳自由變數的個數 (0 = 唯一解),
// x 是其中一組解 (自由變數設 0)
// 模質數: 除法改乘反元素, 主元找不是 0 的就好
typedef vector<double> vd;
const double EPS = 1e-9;
int gauss(vector<vd> a, vd &x) {
  int n = a.size(), m = a[0].size() - 1, row = 0;
  vector<int> where(m, -1); // 變數 j 的主元在第幾列
  for (int j = 0; j < m && row < n; j++) {
    int p = row; // 選絕對值最大的當主元, 誤差比較小
    for (int i = row; i < n; i++)
      if (abs(a[i][j]) > abs(a[p][j])) p = i;
    if (abs(a[p][j]) < EPS) continue;
    swap(a[p], a[row]);
    where[j] = row;
    for (int i = 0; i < n; i++) {
      if (i == row) continue;
      double c = a[i][j] / a[row][j];
      for (int k = j; k <= m; k++)
        a[i][k] -= c * a[row][k];
    }
    row++;
  }
  x.assign(m, 0);
  for (int j = 0; j < m; j++) {
    int i = where[j];
    if (i != -1) x[j] = a[i][m] / a[i][j];
  }
  for (int i = row; i < n; i++) // 剩下的列是 0 = b[i]
    if (abs(a[i][m]) > EPS) return -1;
  return m - row;
}
