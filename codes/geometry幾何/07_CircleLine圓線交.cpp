// 圓和直線的交點: 0, 1 (相切) 或 2 個
// 2 個時沿 l.a -> l.b 的方向排序
vector<Pt> CircleLineInter(Cir c, Line l) {
    Pt H = proj(c.o, l);
    Pt dir = unit(l.b - l.a);
    double h = abs(H - c.o);
    if (sgn(h - c.r) > 0) return {};
    double d = sqrt(max((ld)0, c.r * c.r - h * h));
    if (sgn(d) == 0) return {H};
    return {H - dir *d, H + dir * d};
}