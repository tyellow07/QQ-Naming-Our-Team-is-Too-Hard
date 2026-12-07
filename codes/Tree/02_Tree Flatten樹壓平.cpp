// 要 Euler Tour 的 in, out 和 BIT (fenwick)
fenwick subBit(N), pathBit(N);
void addVal(int x, int d) {
  subBit.add(in[x], d);
  pathBit.add(in[x], d), pathBit.add(out[x] + 1, -d);
}
int subSum(int x) {
  return subBit.qry(in[x], out[x]);
}
int pathSum(int x) { // 根到 x
  return pathBit.qry(in[x]);
}
// u-v 路徑和 (c = lca): pathSum(u) + pathSum(v)
//   - 2 * pathSum(c) + c 的值
