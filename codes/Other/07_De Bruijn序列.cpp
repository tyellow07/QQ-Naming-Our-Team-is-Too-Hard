// 最短的 01 字串, 所有長度 n 的 01 字串都是子字串
// 例: 00110 包含 00, 01, 11, 10 (n = 2)
// solve(n) 後答案在 ans, 長度 2^n + n - 1 (N >= n)
// 點: 長度 n-1 的字串, 接 0/1 是邊, 走一次歐拉迴路
vector<int> edges[1 << (N - 1)];
vector<int> ans;
void dfs(int x) { // Eulerian Circuit
  // 先走 1 的邊就不會卡住, 所以不用遞迴
  // (遞迴深度 2^n 會爆 stack)
  while (edges[x].size()) {
    int u = edges[x].back();
    edges[x].pop_back();
    ans.push_back(u & 1);
    x = u;
  }
}
void solve(int n) {
  if (n == 1) {
    ans = {1, 0};
    return;
  }
  for (int i = 0; i < (1 << (n - 1)); ++i) {
    edges[i].push_back((i << 1) &
        ((1 << (n - 1)) - 1)); // 0 的邊
    edges[i].push_back(((i << 1) + 1) &
        ((1 << (n - 1)) - 1)); // 1 的邊
  }
  // 初始狀態
  for (int i = 0; i < n - 1; ++i) ans.push_back(0);
  dfs(0);
}