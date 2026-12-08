// Node *p 存節點的位址, p->x 就是 (*p).x
// nullptr 是空指標, 不能對它用 -> (會 RE)
// new Node{...} 開新節點, 回傳位址 (不用 delete)
struct Node { int val; Node *nxt; }; // 鏈結串列
Node *head = nullptr; // head -> ... -> nullptr
head = new Node{v, head};     // 插到最前面
p->nxt = new Node{v, p->nxt}; // 插到 p 後面
p->nxt = p->nxt->nxt;         // 刪掉 p 的下一個
for (Node *q = head; q; q = q->nxt) cout << q->val;
// 動態開點: 要改到父節點的 lc/rc, 參數寫 Seg *&t
struct Seg {
  long long sum = 0;
  Seg *lc = nullptr, *rc = nullptr;
};
void add(Seg *&t, int l, int r, int p, int v) {
  if (!t) t = new Seg(); // 空的就開新節點
  t->sum += v;
  if (l == r) return;
  int m = (l + r) / 2;
  if (p <= m) add(t->lc, l, m, p, v);
  else add(t->rc, m + 1, r, p, v);
}
long long qry(Seg *t, int l, int r, int ql, int qr) {
  if (!t || qr < l || r < ql) return 0;
  if (ql <= l && r <= qr) return t->sum;
  int m = (l + r) / 2;
  return qry(t->lc, l, m, ql, qr) +
         qry(t->rc, m + 1, r, ql, qr);
}
// Seg *root = nullptr; add(root, 0, 1e9, p, v);
