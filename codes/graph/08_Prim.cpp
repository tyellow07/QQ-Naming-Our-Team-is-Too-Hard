// 最小生成樹 O(ElogV), 點 1..n, G[u] = {v, w}, 不連通回傳 -1
vector<pair<int, int>> G[MXN];
long long prim(int n) {
  vector<bool> vis(n + 1, false);
  priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
  pq.push({0, 1});
  long long res = 0; int cnt = 0;
  while (!pq.empty()) {
    auto [w, u] = pq.top(); pq.pop();
    if (vis[u]) continue;
    vis[u] = true; res += w; cnt++;
    for (auto [v, c] : G[u])
      if (!vis[v]) pq.push({c, v});
  }
  return cnt == n ? res : -1;
}
