struct Cir { 
    Pt o;
    ld r; 
    // p 在圓內或圓上
    bool inside(Pt p) { return sgn(abs(p - o) - r) <= 0; }
};
// 兩圓相離或外切 (沒有重疊面積)
bool disjunct(const Cir &a, const Cir &b) {
    return sgn(abs(a.o - b.o) - a.r - b.r) >= 0; 
}
// 圓 a 包含圓 b (可以內切)
bool contain(const Cir &a, const Cir &b) {
    return sgn(a.r - b.r - abs(a.o - b.o)) >= 0; 
}