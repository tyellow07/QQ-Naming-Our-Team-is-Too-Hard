// 三維凸包 O(n^2), 要 Point3D; 點不能全部共面
// F: 三角形的面 (p 的編號), 從外面看是逆時針
// p 的順序會被換掉, 要用 h.p[f.a], 不是原本的陣列
struct Hull3D {
  struct Face { int a, b, c; };
  vector<P3> p;
  vector<Face> F;
  ld vol(Face f, P3 q) {
    return volume(p[f.a], p[f.b], p[f.c], q);
  }
  Hull3D(const vector<P3> &_p) : p(_p) {
    int n = p.size();
    auto pick = [&](int i, auto ok) { // 前 4 點不共面
      swap(p[i], *find_if(p.begin(), p.end(), ok));
    };
    pick(1, [&](P3 q) { return sgn(abs(q - p[0])); });
    pick(2, [&](P3 q) {
      return sgn(abs(cross3(p[0], p[1], q)));
    });
    pick(3, [&](P3 q) {
      return sgn(volume(p[0], p[1], p[2], q));
    });
    vector<vector<int>> vis(n, vector<int>(n));
    F = {{0, 1, 2}, {2, 1, 0}};
    for (int i = 3; i < n; i++) {
      vector<Face> nxt;
      for (auto f : F) {
        int d = sgn(vol(f, p[i])); // > 0: i 看得到
        if (d <= 0) nxt.push_back(f);
        vis[f.a][f.b] = vis[f.b][f.c] = d;
        vis[f.c][f.a] = d;
      }
      // 看得到和看不到的面之間的邊, 和 i 組成新的面
      auto add = [&](int x, int y) {
        if (vis[x][y] > 0 && vis[y][x] <= 0)
          nxt.push_back({x, y, i});
      };
      for (auto f : F)
        add(f.a, f.b), add(f.b, f.c), add(f.c, f.a);
      F = nxt;
    }
  }
  ld getVolume() {
    ld v = 0;
    for (auto f : F) v += vol(f, p[0]);
    return -v / 6;
  }
  ld getArea() { // 表面積
    ld s = 0;
    for (auto f : F)
      s += abs(cross3(p[f.a], p[f.b], p[f.c]));
    return s / 2;
  }
  // 面數: 共面的三角形算同一面, O(F^2)
  int faceCount() {
    auto same = [&](Face s, Face t) {
      for (int q : {t.a, t.b, t.c})
        if (sgn(vol(s, p[q]))) return false;
      return true;
    };
    int cnt = 0;
    for (int i = 0; i < (int)F.size(); i++) {
      bool ok = true;
      for (int j = 0; j < i; j++)
        if (same(F[i], F[j])) ok = false;
      cnt += ok;
    }
    return cnt;
  }
};
