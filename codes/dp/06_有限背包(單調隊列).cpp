// O(nW): 第 i 種物品重 w[i], 價值 v[i], 有 c[i] 個, 容量 W
// 依 j mod w 分組, dp[j] = max(pre[j - t*w] + t*v), 0 <= t <= c
// 恰好裝滿: dp 初始化成 -INF, dp[0] = 0
long long knapsack(int W, const vector<int> &w, const vector<long long> &v, const vector<int> &c) {
  vector<long long> dp(W + 1, 0), pre;
  for (int i = 0; i < (int)w.size(); i++) {
    pre = dp;
    for (int r = 0; r < w[i] && r <= W; r++) {
      deque<pair<int, long long>> dq; // {k, pre[r + k*w] - k*v}, 值遞減
      for (int k = 0, j = r; j <= W; k++, j += w[i]) {
        long long val = pre[j] - k * v[i];
        while (!dq.empty() && dq.back().second <= val) dq.pop_back();
        dq.push_back({k, val});
        while (dq.front().first < k - c[i]) dq.pop_front();
        dp[j] = dq.front().second + k * v[i];
      }
    }
  }
  return dp[W];
}
