// 兩個凸包的最近距離, 相交或包含時是 0
// A, B 要是 Hull() 的結果 (至少 3 點)
// 要 Minkowski, PtInPoly, PtSegDist
ld ConvexDist(const vector<Pt> &A, vector<Pt> B) {
  for (auto &p : B) p = Pt{} - p; // -B 也是逆時針
  vector<Pt> C = Minkowski(A, B); // {a - b}
  if (inPoly(Pt{}, C)) return 0;
  ld ans = 1e30;
  for (int i = 0, n = C.size(); i < n; i++) {
    Line e{C[i], C[(i + 1) % n]};
    ans = min(ans, (ld)PtSegDist(Pt{}, e));
  }
  return ans;
}
