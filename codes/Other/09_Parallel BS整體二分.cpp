// 整體二分: 區間第 k 小, 可以單點修改
// 答案在 [lo, hi], O((n + q) log n log(hi - lo))
// 所有操作照時間順序放進 ops, 一起二分答案:
//   初始 a[i] = v       : {1, i, v, 1}
//   修改 a[i] 從 v 變 w : {1, i, v, -1}, {1, i, w, 1}
//   詢問 [l, r] 第 k 小 : {2, l, r, k, id}
// 位置 1..n (< MXN), solve(lo, hi, ops) 之後答案在
// ans[id]; ops 會被清空, hi - lo 要在 int 內
struct Op { int type, x, y, k, id; };
int bit[MXN], ans[MXN];
void add(int i, int v) {
  for (; i < MXN; i += i & -i) bit[i] += v;
}
int qry(int i) {
  int r = 0;
  for (; i > 0; i -= i & -i) r += bit[i];
  return r;
}
void solve(int lo, int hi, vector<Op> &ops) {
  if (ops.empty()) return;
  if (lo == hi) {
    for (auto &o : ops)
      if (o.type == 2) ans[o.id] = lo;
    return;
  }
  int mid = lo + (hi - lo) / 2; // 負數也要往下取整
  vector<Op> L, R;
  for (auto &o : ops) {
    if (o.type == 1) { // 值 <= mid 的才加進 BIT
      if (o.y <= mid) add(o.x, o.k), L.push_back(o);
      else R.push_back(o);
    } else { // 區間裡 <= mid 的有 c 個
      int c = qry(o.y) - qry(o.x - 1);
      if (o.k <= c) L.push_back(o);
      else o.k -= c, R.push_back(o);
    }
  }
  for (auto &o : L) if (o.type == 1) add(o.x, -o.k);
  vector<Op>().swap(ops); // 先釋放, 記憶體 O(n + q)
  solve(lo, mid, L), solve(mid + 1, hi, R);
}
