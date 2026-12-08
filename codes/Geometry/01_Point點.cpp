// 點和向量 (Pt = pt<ld>), 其他幾何模板都要用
using ld = long double;
template<class T>
struct pt {
  T x, y;
  pt(T _x, T _y) : x(_x), y(_y) {}
  pt() : x(0), y(0) {}

  pt operator * (T c) const {
    return pt(x * c, y * c);
  }
  pt operator / (T c) const {
    return pt(x / c, y / c);
  }
  pt operator + (pt a) const {
    return pt(x + a.x, y + a.y);
  }
  pt operator - (pt a) const {
    return pt(x - a.x, y - a.y);
  }
  // 內積 a * b; 外積 a ^ b > 0: b 在 a 的逆時針側
  T operator * (pt a) const {
    return x * a.x + y * a.y;
  }
  T operator ^ (pt a) const {
    return x * a.y - y * a.x;
  }

  bool operator < (pt a) const {
    return x < a.x || (x == a.x && y < a.y);
  }
  bool operator == (pt a) const {
    return x == a.x and y == a.y;
  }
  bool operator > (pt a) const { return a < *this; }
  bool operator != (pt a) const {
    return !(*this == a);
  }
  // ori > 0: c 在 a->b 左邊 (a, b, c 逆時針)
  friend T ori(pt a, pt b, pt c) {
    return (b - a) ^ (c - a);
  }
  friend T abs2(pt a) { return a * a; } // 長度平方
};
const ld pi = acos(-1);
const ld eps = 1e-8L;
using Pt = pt<ld>;
// x 的正負號 (|x| < eps 當 0), 就是 dcmp
int sgn(ld x) { return (x > -eps) - (x < eps); }
ld abs(Pt a) { return sqrt(abs2(a)); } // 長度
// 向量的角度, 範圍 (-pi, pi]
ld arg(Pt x) { return atan2(x.y, x.x); }
// 極角排序: sort(v.begin(), v.end(), argcmp)
// 順序是角度 (-pi, pi]: 從第三象限開始逆時針,
// 負 x 軸排最後; 同方向的點視為相等
// 以 c 為中心排序: 比較 argcmp(a - c, b - c)
bool argcmp(Pt a, Pt b) { // arg(a) < arg(b)
  int f = (Pt{a.y, -a.x} > Pt{} ? 1 : -1) *
          (a != Pt{});
  int g = (Pt{b.y, -b.x} > Pt{} ? 1 : -1) *
          (b != Pt{});
  return f == g ? (a ^ b) > 0 : f < g;
}
Pt unit(Pt x) { return x / abs(x); } // 單位向量
Pt rotate(Pt u) { // 逆時針轉 90 度
  return {-u.y, u.x};
}
Pt rotate(Pt u, ld a) { // 逆時針轉 a 弧度
  Pt v{sin(a), cos(a)};
  return {u ^ v, u * v};
}

istream &operator>>(istream &s, Pt &a) {
  return s >> a.x >> a.y;
}
ostream &operator<<(ostream &s, const Pt &a) {
  return s << "(" << a.x << ", " << a.y << ")";
}

bool collinearity(Pt a, Pt b, Pt c) {  // 三點共線
  return sgn((b - a) ^ (c - a)) == 0;
}


