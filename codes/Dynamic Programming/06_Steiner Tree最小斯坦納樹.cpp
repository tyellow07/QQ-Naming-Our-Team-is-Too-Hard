int dp[MXN][(1 << 11)], vis[MXN];
// dp[i][S] -> 選了前K個點 以第i個點為第K+1個點的
// 生成(1..K+1)的最小生成樹, O(3^K N + 2^K E log E)
for (int s = 0; s < (1 << K); s++)
  for (int i = 1; i <= N; i++) dp[i][s] = INF;
for (int j = 0; j < K; j++) dp[j + 1][(1 << j)] = 0;
for (int s = 0; s < (1 << K); s++) {
  for (int i = 1; i <= N; i++) {
    for (int a = s; a; a = (a - 1) & s)
      dp[i][s] = min(dp[i][s],
                     dp[i][s ^ a] + dp[i][a]); // node
  }
  memset(vis, 0, sizeof(vis));
  priority_queue<pair<int, int>,
    vector<pair<int, int>>, greater<>> Q;
  for (int i = 1; i <= N; i++) Q.emplace(dp[i][s], i);
  while (Q.size()) {
    auto [d, u] = Q.top(); Q.pop();
    if (vis[u]) continue;
    vis[u] = 1;
    for (auto [v, w] : E[u]) {
      if (dp[u][s] + w < dp[v][s]) {
        dp[v][s] = dp[u][s] + w;
        Q.emplace(dp[v][s], v);
      }
    }
  }
}
for (int i = K + 1; i <= N; i++)
  cout << dp[i][(1 << K) - 1] << '\n';