// 01 bitwise trie, 數字在 [0, 2^23)
struct trie {
  trie *nxt[2] = {};
  int cnt = 0; // 紀錄有多少個數字以此節點結尾
  int sz = 0;  // 有多少數字的前綴包括此節點
};
trie *root = new trie(); // 清空: 重新 new 一個
void insert(int x) {
  trie *now = root; // 每次從根節點開始
  for (int i = 22; i >= 0; i--) { // 從最高位開始
    now->sz++;
    int b = x >> i & 1; // 第 i 個位元是 0 還是 1
    if (!now->nxt[b]) now->nxt[b] = new trie();
    now = now->nxt[b];
  }
  now->cnt++;
  now->sz++;
}
// max(x ^ y), y 是插入過的數 (trie 不能是空的)
int maxXor(int x) {
  trie *now = root;
  int res = 0;
  for (int i = 22; i >= 0; i--) {
    int b = x >> i & 1;
    if (now->nxt[!b]) res |= 1 << i, b = !b;
    now = now->nxt[b];
  }
  return res;
}
