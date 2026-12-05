// 三角形的心, a, b, c 不能共線
// 外心: 外接圓圓心, 半徑 abs(a - Center(a, b, c))
// 要線線交
Pt Center(Pt a, Pt b, Pt c) {
  Pt x = (a + b) / 2, y = (b + c) / 2;
  Line l1{x, x + rotate(b - a)};
  Line l2{y, y + rotate(c - b)};
  return LineInter(l1, l2);
}
// 內心: 內切圓圓心, 半徑 = 2 * 面積 / 周長
Pt InCenter(Pt a, Pt b, Pt c) {
  ld x = abs(b - c), y = abs(c - a), z = abs(a - b);
  return (a * x + b * y + c * z) / (x + y + z);
}
// 重心: 三條中線的交點
Pt Centroid(Pt a, Pt b, Pt c) {
  return (a + b + c) / 3;
}
// 垂心: 三條高的交點
Pt OrthoCenter(Pt a, Pt b, Pt c) {
  return a + b + c - Center(a, b, c) * 2;
}
