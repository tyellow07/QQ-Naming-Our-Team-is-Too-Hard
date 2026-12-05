bool cover(Line L, Line P, Line Q) {
    // PtSide(LineInter(P, Q), L) <= 0 或 P, Q 平行
    // 整數座標 (|x| <= 4e7) 用 __int128 才精確
    // 座標不是整數: 把 __int128 全部換成 ld
    __int128 v = P.dir() ^ Q.dir();
    __int128 u = (Q.a - P.a) ^ Q.dir();
    __int128 c1 = L.dir() ^ (P.a - L.a);
    __int128 c2 = L.dir() ^ P.dir();
    return sgn(v * c1 + u * c2) * sgn(v) <= 0;
}
// 半平面交: 每條線 a->b 的左邊是半平面
// 回傳交集的邊 (逆時針), 相鄰兩條的交點是頂點
// 空集合或無界都回傳 {}: 先加一個大框就不會無界
vector<Line> HPI(vector<Line> P) {
    sort(P.begin(), P.end(), [&](Line l, Line m) {
        if (argcmp(l.dir(), m.dir())) return true;
        if (argcmp(m.dir(), l.dir())) return false;
        return ori(m.a, m.b, l.a) > 0;
    });
    int n = P.size(), l = 0, r = -1;
    for (int i = 0; i < n; i++) {
        if (i and !argcmp(P[i - 1].dir(), P[i].dir())) continue;
        while (l < r and cover(P[i], P[r - 1], P[r])) r--;
        while (l < r and cover(P[i], P[l], P[l + 1])) l++;
        P[++r] = P[i];
    }
    while (l < r and cover(P[l], P[r - 1], P[r])) r--;
    while (l < r and cover(P[r], P[l], P[l + 1])) l++;
    if (r - l <= 1 or !argcmp(P[l].dir(), P[r].dir()))
        return {}; // empty
    if (cover(P[l + 1], P[l], P[r]))
        return {}; // infinity
    return vector(P.begin() + l, P.begin() + r + 1);
}