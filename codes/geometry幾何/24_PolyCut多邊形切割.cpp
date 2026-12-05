// 用直線 L 切多邊形 P, 留下 L 左邊 (含線上) 的部分
// P 凸的話結果也是凸的; 要線線交
vector<Pt> PolyCut(const vector<Pt> &P, Line L) {
  vector<Pt> res;
  int n = P.size();
  for (int i = 0; i < n; i++) {
    Pt a = P[i], b = P[(i + 1) % n];
    int sa = PtSide(a, L), sb = PtSide(b, L);
    if (sa >= 0) res.push_back(a);
    if (sa * sb < 0)
      res.push_back(LineInter(L, {a, b}));
  }
  return res;
}
