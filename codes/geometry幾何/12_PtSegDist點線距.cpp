// 點 p 到線段 l 的距離
double PtSegDist(Pt p, Line l) {
    ld ans = min(abs(p - l.a), abs(p - l.b));
    if (sgn(abs(l.a - l.b)) == 0)  return ans;
    if (sgn((l.a - l.b) * (p - l.b)) < 0) return ans;
    if (sgn((l.b - l.a) * (p - l.a)) < 0) return ans;
    return min(ans, abs(ori(p, l.a, l.b)) / abs(l.a - l.b));
}
double SegDist(Line l, Line m) { // 線段距離, 要線線交
    if (isInter(l, m)) return 0;
    return min({PtSegDist(l.a, m), PtSegDist(l.b, m),
            PtSegDist(m.a, l), PtSegDist(m.b, l)});
}
// 兩點等速從 l.a 走到 l.b, m.a 走到 m.b 的最近距離
double MovingDist(Line l, Line m) {
    return PtSegDist({0, 0}, {l.a - m.a, l.b - m.b});
}