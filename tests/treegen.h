// 隨機樹: 回傳 par (1-base, par[root] = 0), 點的編號打亂
vector<int> randTree(int n, mt19937 &R, int shape) {
  vector<int> perm(n + 1), par(n + 1, 0); iota(perm.begin(), perm.end(), 0); shuffle(perm.begin() + 1, perm.end(), R);
  for (int i = 2; i <= n; i++) { int pi = shape == 0 ? 1 + R() % (i - 1) : shape == 1 ? i - 1 : (shape == 2 ? 1 : max(1, i - 1 - (int)(R() % 3))); par[perm[i]] = perm[pi]; }
  return par;
}
