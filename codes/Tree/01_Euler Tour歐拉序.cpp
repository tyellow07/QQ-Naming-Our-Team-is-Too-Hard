// x 的子樹 = 時間戳 [in[x], out[x]]
int timing = 0;
int in[N], out[N];
void dfs(int u) {
  in[u] = ++timing; // 這時進入 u
  for (int nxt : g[u]) dfs(nxt); // 跑過所有孩子
  out[u] = timing; // 這時離開 u, 不會 ++
}