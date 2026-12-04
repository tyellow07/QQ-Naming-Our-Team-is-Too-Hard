// 暴力最小割: 點 lo..hi, 枚舉含 s 不含 t 的集合
long long bruteCut(int lo, int hi, int s, int t, const vector<array<int, 3>> &es) {
  int n = hi - lo + 1; long long best = LLONG_MAX;
  for (int S = 0; S < (1 << n); S++) {
    if (!(S >> (s - lo) & 1) || (S >> (t - lo) & 1)) continue;
    long long c = 0; for (auto [u, v, w] : es) if ((S >> (u - lo) & 1) && !(S >> (v - lo) & 1)) c += w;
    best = min(best, c);
  }
  return best;
}
