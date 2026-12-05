// 凸包: 逆時針, 共線的點會刪掉
// 從 x 最小 (一樣時 y 最小) 的點開始
vector<Pt> Hull(vector<Pt> P) {
    sort(P.begin(), P.end());
    P.erase(unique(P.begin(), P.end()), P.end());
    if (P.size() <= 1) return P;
    for (int i = (int)P.size() - 2; i >= 0; i--)
        P.push_back(P[i]);
    vector<Pt> stk;
    for (auto p : P) {
        auto it = stk.rbegin();
        while (stk.rend() - it >= 2 and \
            ori(*next(it), *it, p) <= 0 and \
            (*next(it) < *it) == (*it < p)) {
            it++;
        }
        stk.resize(stk.rend() - it);
        stk.push_back(p);
    }
    stk.pop_back();
    return stk;
}