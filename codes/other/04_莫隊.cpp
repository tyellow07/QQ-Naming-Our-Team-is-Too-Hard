// 離線區間詢問 [l, r] (0-base), O((n+q)sqrt(n))
// 範例: 區間不同數字個數 (a[i] 要先離散化)
// 換題目改 add / del / cur
struct Query { int l, r, id; };
int a[MXN], cnt[MXN];
vector<int> mo(int n, vector<Query> Q) {
  int B = max(1, (int)sqrt(n));
  sort(Q.begin(), Q.end(),
       [&](const Query &x, const Query &y) {
    if (x.l / B != y.l / B) return x.l / B < y.l / B;
    // 奇偶優化
    return (x.l / B) & 1 ? x.r > y.r : x.r < y.r;
  });
  vector<int> ans(Q.size());
  int L = 0, R = -1, cur = 0;
  auto add = [&](int i) {
    if (cnt[a[i]]++ == 0) cur++;
  };
  auto del = [&](int i) {
    if (--cnt[a[i]] == 0) cur--;
  };
  for (auto &q : Q) {
    while (L > q.l) add(--L);
    while (R < q.r) add(++R);
    while (L < q.l) del(L++);
    while (R > q.r) del(R--);
    ans[q.id] = cur;
  }
  return ans;
}
