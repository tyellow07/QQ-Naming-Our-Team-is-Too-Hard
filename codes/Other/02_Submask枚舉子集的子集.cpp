// 枚舉每個 mask 的每個子集 s, 全部加起來 O(3^n)
// s 從 mask 開始由大到小, 最後是 0 (空集合)
// (s - 1) & mask = 比 s 小的下一個 mask 的子集
for (int mask = 0; mask < (1 << n); mask++) {
  for (int s = mask; ; s = (s - 1) & mask) {
    // 在這裡處理 (mask, s)
    if (s == 0) break;
  }
}
// 只要非空子集的話:
//   for (int s = mask; s; s = (s - 1) & mask)
