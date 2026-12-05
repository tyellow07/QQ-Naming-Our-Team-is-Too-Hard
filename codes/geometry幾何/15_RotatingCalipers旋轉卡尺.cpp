// 最遠點對的距離平方, hull 要是 Hull() 的結果
auto RotatingCalipers(const vector<Pt> &hull) {
    int n = hull.size();
    auto ret = abs2(hull[0]);
    ret = 0;
    if (hull.size() <= 2) return abs2(hull[0] - hull.back());
    for (int i = 0, j = 2; i < n; i++) {
        Pt a = hull[i], b = hull[(i + 1) % n];
        while(ori(hull[j], a, b) <
             (ori(hull[(j + 1) % n], a, b)))
            j = (j + 1) % n;
        ret = max(ret, abs2(a - hull[j]));
        ret = max(ret, abs2(b - hull[j]));
    }
    return ret;
}