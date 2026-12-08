// 例題: [0, N] 中相鄰兩位差 >= 2 的數有幾個 (含 0)
// 呼叫 dfs(0, 0, true, true, to_string(N)),
// 換 N 前清空 v
// pre 存字元 '0'~'9', 所以 PRE_NUM 要 >= 58
// 位置, 前一位, 前導0, 貼上界
long long dp[MXN_BIT][PRE_NUM][2][2];
bool v[MXN_BIT][PRE_NUM][2][2];
long long dfs(int i, int pre, bool lim, bool f0,
              const string& str) {
  if (v[i][pre][f0][lim])  return dp[i][pre][f0][lim];
  v[i][pre][f0][lim] = true;

  if (i == (int)str.size())
    return dp[i][pre][f0][lim] = 1;

  long long ret = 0, h = lim ? str[i] : '9';

  for (int j = '0'; j <= h; j++) {
    if (abs(j - pre) >= 2 || f0) {
      ret += dfs(i + 1, j, j == h && lim,
                 f0 && j == '0', str);
  } }
  return dp[i][pre][f0][lim] = ret;
}