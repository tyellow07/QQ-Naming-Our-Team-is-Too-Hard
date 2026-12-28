// 無向圖最小環 (至少 3 個點), O(V^3), 點 0..n-1
// 邊權 >= 0, w[i][j] = 邊權, 沒邊放 INF, 重邊取 min
// 回傳環的邊權和, 沒有環回傳 INF
// 有向圖: d[i][i] 初始放 INF, 只跑 Floyd,
//         答案是最小的 d[i][i]
const long long INF = LLONG_MAX / 4;
long long minCycle(vector<vector<long long>> &w) {
  int n = w.size();
  long long ans = INF;
  vector<vector<long long>> d = w; // 最短路
  for (int k = 0; k < n; k++) {
    // 環上編號最大的點是 k, 兩個鄰居是 i, j
    // 這時 d[i][j] 只經過編號 < k 的點, 不會走到 k
    for (int i = 0; i < k; i++)
      for (int j = i + 1; j < k; j++)
        ans = min(ans, d[i][j] + w[i][k] + w[k][j]);
    // Floyd: 開放 k 當中繼點
    for (int i = 0; i < n; i++)
      for (int j = 0; j < n; j++)
        d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
  }
  return ans;
}
