// 最小外接矩形 {最小面積, 最小周長}, 旋轉卡尺 O(n)
// h 要是 Hull() 的結果, 至少 3 個點
pair<ld, ld> MinRect(const vector<Pt> &h) {
  int n = h.size();
  ld area = 1e30, peri = 1e30;
  Pt a, e;
  auto nx = [&](int k) { return (k + 1) % n; };
  auto cr = [&](int k) { return e ^ (h[k] - a); };
  auto dt = [&](int k) { return e * (h[k] - a); };
  // 矩形的一邊貼著凸包的邊 i, u: 離邊最遠的點
  // r, l: 投影到邊的方向上最大、最小的點
  for (int i = 0, u = 1, r = 1, l = 1; i < n; i++) {
    a = h[i], e = h[nx(i)] - h[i];
    while (cr(nx(u)) > cr(u)) u = nx(u);
    while (dt(nx(r)) > dt(r)) r = nx(r);
    if (i == 0) l = nx(r);
    while (dt(nx(l)) < dt(l)) l = nx(l);
    ld w = (dt(r) - dt(l)) / abs(e);
    ld ht = cr(u) / abs(e);
    area = min(area, w * ht);
    peri = min(peri, 2 * (w + ht));
  }
  return {area, peri};
}
