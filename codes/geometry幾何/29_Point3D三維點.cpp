// 三維點, 要 Point 的 ld, Pt
struct P3 {
  ld x, y, z;
  P3 operator+(P3 b) const {
    return {x + b.x, y + b.y, z + b.z};
  }
  P3 operator-(P3 b) const {
    return {x - b.x, y - b.y, z - b.z};
  }
  P3 operator*(ld k) const {
    return {x * k, y * k, z * k};
  }
  P3 operator/(ld k) const {
    return {x / k, y / k, z / k};
  }
  // 內積
  ld operator*(P3 b) const {
    return x * b.x + y * b.y + z * b.z;
  }
  // 外積
  P3 operator^(P3 b) const {
    return {y * b.z - z * b.y, z * b.x - x * b.z,
            x * b.y - y * b.x};
  }
};
ld abs(P3 a) { return sqrt(a * a); }
// 法向量 (b - a) ^ (c - a), 長度是三角形面積 * 2
P3 cross3(P3 a, P3 b, P3 c) {
  return (b - a) ^ (c - a);
}
// 6 倍有向體積: d 在法向量 cross3(a, b, c) 那側 > 0
// 點 d 到平面 abc 的距離 = |volume| / abs(cross3)
ld volume(P3 a, P3 b, P3 c, P3 d) {
  return cross3(a, b, c) * (d - a);
}
// p 繞過原點的軸 axis 轉 t 弧度 (右手定則)
P3 rotate(P3 p, ld t, P3 axis) {
  P3 u = axis / abs(axis);
  return u * (u * p) * (1 - cos(t)) + p * cos(t) +
         (u ^ p) * sin(t);
}
// p 投影到平面 abc 的二維座標: a 是原點, a->b 是
// x 軸, 從法向量那側看是逆時針
Pt proj(P3 a, P3 b, P3 c, P3 p) {
  P3 e1 = b - a, e2 = c - a;
  e1 = e1 / abs(e1);
  e2 = e2 - e1 * (e2 * e1);
  e2 = e2 / abs(e2);
  return {(p - a) * e1, (p - a) * e2};
}
