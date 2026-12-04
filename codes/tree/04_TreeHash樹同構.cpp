// 有根樹同構: 兩棵樹同構 <=> 根的值相同
// 無根樹: 用重心當根 (重心最多兩個, 都算)
// 方法 1: 每種子樹給一個編號, 不會碰撞
map<vector<int>, int> id;
int dfs(int x, int f) {
    vector<int> s;
    for (int u : E[x]) {
        if (u == f) continue;
        s.push_back(dfs(u, x));
    }
    sort(s.begin(), s.end());
    if (!id.count(s)) id[s] = id.size();
    return id[s];
}
// 方法 2: hash, 要 random 的 XORShift 的 shift
ull hashDfs(int x, int f) {
    ull ret = 1; // 需要常數
    for (int u : E[x]) {
        if (u == f) continue;
        ret += shift(hashDfs(u, x));
    }
    return ret;
}
