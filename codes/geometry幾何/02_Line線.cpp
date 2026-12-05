// 直線或線段 a->b
struct Line { 
    Pt a, b;
    Pt dir() const { return b - a; }
};
// p 在直線 a->b 左邊 1, 線上 0, 右邊 -1
int PtSide(Pt p, Line L) {
    // return sgn(ori(L.a, L.b, p) / abs(L.a - L.b));
    return sgn(ori(L.a, L.b, p));
}
// p 在線段 L 上 (含端點)
bool PtOnSeg(Pt p, Line L) {
    return PtSide(p, L) == 0 and sgn((p - L.a) * (p - L.b)) <= 0;
}
// p 投影到直線 l 上的點 (垂足)
Pt proj(Pt p, Line l) {
    Pt dir = unit(l.b - l.a);
    return l.a + dir * (dir * (p - l.a));
}
