const long long inf =
  numeric_limits<long long>::max() / 2;
struct Line {
  // y = ax + b
  long long a{0}, b{-inf};
  long long operator()(long long x) {
    return a * x + b;
  }
};
struct Seg { // add, qry: O(log C), C = r - l
  int l, r;
  Seg *ls{}, *rs{};
  Line f{};
  Seg(int _l, int _r) : l(_l), r(_r) {}
  void add(Line g) {
    int mid = l + (r - l) / 2; // 負數也要往下取整
    if (g(mid) > f(mid)) swap(g, f);
    if (g.b == -inf || r - l == 1) return;
    if (g.a < f.a) {
      if (!ls) ls = new Seg(l, mid);
      ls->add(g);
    } else {
      if (!rs) rs = new Seg(mid, r);
      rs->add(g);
    }
  }
  long long qry(long long x) {
    int mid = l + (r - l) / 2;
    long long y = f(x);
    if (x <  mid && ls) y = max({y, ls->qry(x)});
    if (x >= mid && rs) y = max({y, rs->qry(x)});
    return y;
  }
};
// 新增線段 [ql, qr), O(log^2 C)
auto add = [&](Line g, int ql, int qr) {
  auto find = [&](auto &&self, Seg * now,
                  int l, int r) -> void {
    if (ql <= l && r <= qr) {
      now->add(g);
      return;
    }
    int mid = l + (r - l) / 2;
    if (ql < mid) {
      if (!now->ls) now->ls = new Seg(l, mid);
      self(self, now->ls, l, mid);
    }
    if (qr > mid) {
      if (!now->rs) now->rs = new Seg(mid, r);
      self(self, now->rs, mid, r);
    }
  };
  find(find, st, -ninf, ninf);
};
// Seg *st = new Seg(-ninf, ninf); // [l, r)