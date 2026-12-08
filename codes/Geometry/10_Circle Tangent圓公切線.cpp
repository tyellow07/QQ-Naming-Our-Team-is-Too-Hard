// 兩圓公切線: sign1 = 1 外公切線, -1 內公切線
// 每條線的 a, b 分別是 c1, c2 上的切點
// 兩圓相切處的那條: 會回傳兩條一樣的, b 不是切點
vector<Line> CircleTangent(Cir c1, Cir c2,
                           int sign1) {
  vector<Line> ret;
  ld d_sq = abs2(c1.o - c2.o);
  if (sgn(d_sq) == 0) return ret;
  ld d = sqrt(d_sq);
  Pt v = (c2.o - c1.o) / d;
  ld c = (c1.r - sign1 * c2.r) / d;
  if (c * c > 1) return ret;
  ld h = sqrt(max((ld)0, 1 - c * c));
  for (int sign2 = 1; sign2 >= -1; sign2 -= 2) {
    Pt n = Pt(v.x * c - sign2 * h * v.y,
              v.y * c + sign2 * h * v.x);
    Pt p1 = c1.o + n * c1.r;
    Pt p2 = c2.o + n * (c2.r * sign1);
    if (sgn(p1.x - p2.x) == 0 &&
        sgn(p1.y - p2.y) == 0)
      p2 = p1 + rotate(c2.o - c1.o);
    ret.push_back({p1, p2});
  }
  return ret;
}