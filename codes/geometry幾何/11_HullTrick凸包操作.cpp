// 凸包操作: A 要是 Hull() 的結果, 查詢 O(log n)
struct Convex {
    int n; 
    vector<Pt> A, V, L, U;
    Convex(const vector<Pt> &_A) : A(_A), n(_A.size()) { // n >= 3
        auto it = max_element(A.begin(), A.end());
        L.assign(A.begin(), it + 1);
        U.assign(it, A.end()), U.push_back(A[0]);
        for (int i = 0; i < n; i++) {
            V.push_back(A[(i + 1) % n] - A[i]);
        }
    }
    template<class F>
    int inside(Pt p, const vector<Pt> &h, F f) {
        auto it = lower_bound(h.begin(), h.end(), p, f);
        if (it == h.end()) return 0;
        if (it == h.begin()) return p == *it;
        return 1 - sgn(ori(*prev(it), p, *it));
    }
    // p 在凸包外 0, 邊上 1, 內部 2
    int inside(Pt p) { 
        return min(inside(p, L, less{}), inside(p, U, greater{}));
    }
    static bool cmp(Pt a, Pt b) { return sgn(a ^ b) > 0; }
    // 方向 v 的切線碰到的頂點 (凸包在切線左邊)
    // 有邊和 v 平行時: close 取它的起點, 否則取終點
    int tangent(Pt v, bool close = true) {
        assert(v != Pt{});
        auto l = V.begin(), r = V.begin() + L.size() - 1;
        if (v < Pt{}) l = r, r = V.end();
        if (close) return (lower_bound(l, r, v, cmp) - V.begin()) % n;
        return (upper_bound(l, r, v, cmp) - V.begin()) % n;
    } 
    // 兩切點 {t0, t1}, A[t0] 順時針到 A[t1]
    // 是靠近 p 的那一側; 共線時取遠的頂點
    // (凸包全在 p->A[t0] 左邊, p->A[t1] 右邊)
    // p 在頂點 s 上: {s+1, s-1}
    // p 在邊 (i, i+1) 上: {i+1, i}
    // p 嚴格在內部回傳 {-1, -1}
    array<int, 2> tangent2(Pt p) {
        array<int, 2> t{-1, -1};
        if (inside(p) == 2) return t;
        if (auto it = lower_bound(L.begin(), L.end(), p); it != L.end() and p == *it) {
            int s = it - L.begin();
            return {(s + 1) % n, (s - 1 + n) % n};
        }
        if (auto it = lower_bound(U.begin(), U.end(), p, greater{}); it != U.end() and p == *it) {
            int s = it - U.begin() + L.size() - 1;
            return {(s + 1) % n, (s - 1 + n) % n};
        }
        for (int i = 0; i != t[0]; i = tangent((A[t[0] = i] - p), 0));
        for (int i = 0; i != t[1]; i = tangent((p - A[t[1] = i]), 1));
        return t;
    }
    int find(int l, int r, Line L) {
        if (r < l) r += n;
        int s = PtSide(A[l % n], L);
        while (l < r) { // 第一個 PtSide != s 的位置
            int m = (l + r) / 2;
            if (PtSide(A[m % n], L) == s) l = m + 1;
            else r = m;
        }
        return l - 1;
    };
    // 直線 L 和凸包的邊 (A[i], A[i+1]) 相交的兩個 i
    // L 沒有穿過凸包 (相離或只碰到) 回傳 {}
    vector<int> intersect(Line L) {
        int l = tangent(L.a - L.b), r = tangent(L.b - L.a);
        if (PtSide(A[l], L) * PtSide(A[r], L) >= 0) return {};
        return {find(l, r, L) % n, find(r, l, L) % n};
    }
};
