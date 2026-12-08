// 旋轉掃描線 O(n^2 log n), 不能有三點共線或重複點
// 用途: 最大/最小面積三角形、直線兩側各有幾個點
// 方向 d 逆時針轉一圈, id 一直是點依 d ^ P[k] 排序
// (到方向 d 直線的有向距離), pos[k]: k 在 id 的位置
void RotatingSweep(const vector<Pt> &P) {
  int n = P.size();
  vector<int> id(n), pos(n);
  vector<pair<int, int>> L; // 所有有序點對
  for (int i = 0; i < n; i++)
    for (int j = 0; j < n; j++)
      if (i != j) L.push_back({i, j});
  sort(L.begin(), L.end(), [&](auto a, auto b) {
    Pt u = P[a.second] - P[a.first];
    Pt v = P[b.second] - P[b.first];
    return argcmp(u, v);
  });
  iota(id.begin(), id.end(), 0);
  // 一開始 d = (-1, -0): 依 y 遞減, 再依 x 遞增
  sort(id.begin(), id.end(), [&](int a, int b) {
    if (P[a].y != P[b].y) return P[a].y > P[b].y;
    return P[a].x < P[b].x;
  });
  for (int k = 0; k < n; k++) pos[id[k]] = k;
  for (auto [i, j] : L) {
    // d = P[j] - P[i], 這時 pos[j] == pos[i] + 1
    // id[0] / id[n-1]: 直線 i->j 右邊 / 左邊最遠的點
    // 在這裡做事
    swap(id[pos[i]], id[pos[j]]);
    swap(pos[i], pos[j]);
  }
}
