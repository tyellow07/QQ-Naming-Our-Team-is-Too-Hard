// 圓心在原點半徑 r 的圓和三角形 (0, a, b) 的交集面積
// 要圓線交、線段; 有向面積再乘 sgn(a ^ b)
// 半徑 r, 夾角 a 到 b 的扇形面積
double SectorArea(Pt a, Pt b, double r) {
    return r * r * atan2(abs(a ^ b), a * b) / 2;
}
double CircleTriangle(Pt a, Pt b, double r) {
    if (sgn(abs(a) - r) <= 0 and sgn(abs(b) - r) <= 0) {
        return abs(a ^ b) / 2;
    }
    if (abs(a) > abs(b)) swap(a, b);
    auto I = CircleLineInter({{}, r}, {a, b});
    I.erase(remove_if(I.begin(), I.end(), [&](Pt x) {
        return !PtOnSeg(x, {a, b}); }), I.end());
    if (I.size() == 1) return abs(a ^ I[0]) / 2 + SectorArea(I[0], b, r);
    if (I.size() == 2) {
        return SectorArea(a, I[0], r) + SectorArea(I[1], b, r) + abs(I[0] ^ I[1]) / 2;
    }
    return SectorArea(a, b, r);
}