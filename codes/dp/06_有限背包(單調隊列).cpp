// 第 i 種: 重 w[i], 價值 v[i], 有 c[i] 個, 容量 W
// O(nW), 依 j mod w 分組做單調隊列
// dp[j] = max(pre[j - t*w] + t*v), 0 <= t <= c
// 恰好裝滿: dp 初始成 -INF, dp[0] = 0
long long knapsack(int W, const vector<int> &w,
  const vector<long long> &v, const vector<int> &c) {
  vector<long long> dp(W + 1, 0), pre;
  for (int i = 0; i < (int)w.size(); i++) {
    pre = dp;
    for (int r = 0; r < w[i] && r <= W; r++) {
      // {k, pre[r + k*w] - k*v}, 值遞減
      deque<pair<int, long long>> dq;
      for (int k = 0, j = r; j <= W; k++, j += w[i]) {
        long long val = pre[j] - k * v[i];
        while (!dq.empty() && dq.back().second <= val)
          dq.pop_back();
        dq.push_back({k, val});
        while (dq.front().first < k - c[i])
          dq.pop_front();
        dp[j] = dq.front().second + k * v[i];
      }
    }
  }
  return dp[W];
}
