pair<ld, pair<int, int>> ClosestPair(vector<Pt> &P) {
    // ans = dis * dis  !!注意ans overflow問題
    if (P.size() == 1) { return {1e200L, {0, 0}}; }
    auto ans = abs2(P[0] - P[1]);
    pair<int, int> ansi;
    auto upd = [&](const Pt &a, const Pt &b) {
        auto dis = abs2(a - b); 
        if (dis < ans) ans = dis, ansi.first = a.id, ansi.second = b.id;
    };
    auto cmpy = [](const Pt &a, const Pt &b) { return a.y < b.y; };

    vector<Pt> t(P.size() + 1);
    function<void(int, int)> rec = [&](int l, int r) {
        if (r - l <= 3) {
            for (int i = l; i <= r; i++)
                for (int j = i + 1; j <= r; j++) upd(P[i], P[j]);
            sort(P.begin() + l, P.begin() + r + 1, cmpy);
            return;
        }

        int m = (l + r) >> 1;
        auto midx = P[m].x; 
        rec(l, m), rec(m + 1, r);
        int tsz = 0;
        inplace_merge(P.begin() + l, P.begin() + m + 1, P.begin() + r + 1, cmpy);
        for (int i = l; i <= r; i++) {
            if (abs(P[i].x - midx) * abs(P[i].x - midx) >= ans) continue;
            for (int j = tsz - 1; j >= 0 && (P[i].y - t[j].y) * (P[i].y - t[j].y) < ans; j--) upd(P[i], t[j]);
            t[tsz++] = P[i];
        }
    };
    sort(P.begin(), P.end());
    rec(0, P.size() - 1);
    return make_pair(sqrt(ans), ansi);
}