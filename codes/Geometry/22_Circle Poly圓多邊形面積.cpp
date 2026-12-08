// 圓 C 和多邊形 P 的交集面積
// P 逆時針 (可以不是凸的), 順時針會變負的
double CirclePoly(Cir C, const vector<Pt> &P) {
  auto arg = [&](Pt p, Pt q) {
    return atan2(p ^ q, p * q);
  };
  double r2 = C.r * C.r / 2;
  auto tri = [&](Pt p, Pt q) {
    Pt d = q - p;
    auto a = (d * p) / abs2(d),
         b = (abs2(p) - C.r * C.r) / abs2(d);
    auto det = a * a - b;
    if (det <= 0) return arg(p, q) * r2;
    auto s = max((ld)0, -a - sqrt(det)),
         t = min((ld)1, -a + sqrt(det));
    if (t < 0 or 1 <= s) return arg(p, q) * r2;
    Pt u = p + d * s, v = p + d * t;
    return arg(p, u) * r2 + (u ^ v) / 2 +
           arg(v, q) * r2;
  };
  double sum = 0.0;
  for (int i = 0; i < P.size(); i++)
    sum += tri(P[i] - C.o,
               P[(i + 1) % P.size()] - C.o);
  return sum;
}