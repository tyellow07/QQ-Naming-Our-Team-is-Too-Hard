struct pSeg { // 修改, 查詢 O(log n)
  struct node {
    int v;
    node *l, *r;
  };
  int n;
  vector<node*> ver;
  node* build(int l, int r) {
    node* x = new node();
    if (l == r) {
      x->v = 0;
      return x;
    }
    int mid = (l + r) / 2;
    x->l = build(l, mid);
    x->r = build(mid + 1, r);
    x->v = x->l->v + x->r->v;
    return x;
  }
  void init(int _n) {
    n = _n + 2;
    ver.push_back(build(0, n - 1));
  }
  int qry(node* now, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) return now->v;
    int mid = (l + r) / 2, ret = 0;
    if (ql <= mid) ret += qry(now->l, l, mid, ql, qr);
    if (qr > mid)
      ret += qry(now->r, mid + 1, r, ql, qr);
    return ret;
  }
  node* upd(node* prv, int l, int r, int p, int v) {
    node* x = new node();
    if (l == r) {
      x->v = prv->v + v; // 累加
      return x;
    }
    int mid = (l + r) / 2;
    if (p <= mid) {
      x->l = upd(prv->l, l, mid, p, v);
      x->r = prv->r;
    } else {
      x->l = prv->l;
      x->r = upd(prv->r, mid + 1, r, p, v);
    }
    x->v = x->l->v + x->r->v;
    return x;
  }
  void addver(int p, int v) {
    ver.push_back(upd(ver.back(), 0, n - 1, p, v));
  }
  // 第 i 版 = 前 i 個數 addver(值, 1) 後, 值域計數
  // query(ver[l - 1], ver[r], 0, n - 1, k):
  // 第 l..r 個數 (1-base) 裡第 k 小的值
  int query(node* a, node* b, int l, int r, int k) {
    if (l == r) return l;
    int mid = (l + r) / 2;
    int num = b->l->v - a->l->v;
    if (num >= k) // 左邊大往左搜
      return query(a->l, b->l, l, mid, k);
    return query(a->r, b->r, mid + 1, r, k - num);
  }
};