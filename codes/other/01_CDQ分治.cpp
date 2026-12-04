// 三維偏序 (陌上花開) O(n log^2 n): 對每個點求
// 有幾個 j != i 使 x_j <= x_i, y_j <= y_i, z_j <= z_i
// 1. 照 (x, y, z) 排序, 相同的點合併成一個, w = 個數
// 2. cdq(0, m - 1), m = 合併後的點數
// 3. 原本每個點的答案 = 它那一點的 res + w - 1
// z 要先離散化成 1..MXN-1
// 先照 x 排序, merge sort 排 y, BIT 動態求 z 的個數
struct Node { int x, y, z, w, res; };
Node arr[MXN], tmp[MXN];
int bit[MXN];
void add(int i, int v) {
    for (; i < MXN; i += i & -i) bit[i] += v;
}
int qry(int i) {
    int r = 0;
    for (; i > 0; i -= i & -i) r += bit[i];
    return r;
}
void cdq(int l, int r) {
    if (l == r) return;
    int m = (l + r) / 2;
    cdq(l, m), cdq(m + 1, r);
    // 兩半各自照 y 排好了, 左半的 x 都 <= 右半的
    int i = l, t = 0;
    for (int j = m + 1; j <= r; j++) {
        while (i <= m && arr[i].y <= arr[j].y) {
            add(arr[i].z, arr[i].w);
            tmp[t++] = arr[i++];
        }
        arr[j].res += qry(arr[j].z); // 計數
        tmp[t++] = arr[j];
    }
    for (int k = l; k < i; k++) // BIT 復原
        add(arr[k].z, -arr[k].w);
    while (i <= m) tmp[t++] = arr[i++];
    for (int k = 0; k < t; k++) arr[l + k] = tmp[k];
}
