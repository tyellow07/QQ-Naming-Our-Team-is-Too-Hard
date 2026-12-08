// 兩圓交點: 0, 1 (相切) 或 2 個, 兩圓重合時不能用
// 從 I[0] 沿圓 a 逆時針到 I[1] 的弧在圓 b 裡面
vector<Pt> CircleInter(Cir a, Cir b) {
  double d2 = abs2(a.o - b.o), d = sqrt(d2);
  if (d < max(a.r, b.r) - min(a.r, b.r) ||
      d > a.r + b.r) return {};
  Pt u = (a.o + b.o) / 2 + (a.o - b.o) *
         ((b.r * b.r - a.r * a.r) / (2 * d2));
  double A = sqrt((a.r + b.r + d) * (a.r - b.r + d) *
                  (a.r + b.r - d) * (-a.r + b.r + d));
  Pt v = rotate(b.o - a.o) * A / (2 * d2);
  if (sgn(v.x) == 0 and sgn(v.y) == 0) return {u};
  return {u - v, u + v};
}