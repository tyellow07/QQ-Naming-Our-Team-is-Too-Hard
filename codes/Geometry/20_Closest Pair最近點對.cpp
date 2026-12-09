// 回傳 {最近距離, {i, j}}, i, j 是兩點在 P 裡的下標
pair<ld, pair<int, int>>
ClosestPair(const vector<Pt> &P) { // O(n log n)
  int n = P.size();
  if (n < 2) return {1e200L, {-1, -1}};
  vector<int> id(n), t(n);
  iota(id.begin(), id.end(), 0);
  sort(id.begin(), id.end(),
       [&](int a, int b) { return P[a] < P[b]; });
  ld ans = abs2(P[id[0]] - P[id[1]]); // 距離平方
  pair<int, int> ansi{id[0], id[1]};
  auto upd = [&](int a, int b) {
    ld d = abs2(P[a] - P[b]);
    if (d < ans) ans = d, ansi = {a, b};
  };
  auto cmpy = [&](int a, int b) {
    return P[a].y < P[b].y;
  };
  function<void(int, int)> rec = [&](int l, int r) {
    if (r - l <= 3) {
      for (int i = l; i <= r; i++)
        for (int j = i + 1; j <= r; j++)
          upd(id[i], id[j]);
      sort(id.begin() + l, id.begin() + r + 1, cmpy);
      return;
    }
    int m = (l + r) / 2;
    ld midx = P[id[m]].x;
    rec(l, m), rec(m + 1, r);
    inplace_merge(id.begin() + l, id.begin() + m + 1,
                  id.begin() + r + 1, cmpy);
    int tsz = 0;
    for (int i = l; i <= r; i++) {
      Pt p = P[id[i]];
      ld dx = p.x - midx;
      if (dx * dx >= ans) continue;
      for (int j = tsz - 1; j >= 0; j--) {
        ld dy = p.y - P[t[j]].y;
        if (dy * dy >= ans) break;
        upd(id[i], t[j]);
      }
      t[tsz++] = id[i];
    }
  };
  rec(0, n - 1);
  return {sqrt(ans), ansi};
}
