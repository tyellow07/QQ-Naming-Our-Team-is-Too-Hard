#!/usr/bin/env python3
"""模板對拍測試: 每個模板都和暴力解 (或另一個寫法) 比對隨機資料.

    python3 tests/run.py               # 全部 (g++ + _GLIBCXX_DEBUG)
    python3 tests/run.py hpi string    # 只跑指定的測試
    python3 tests/run.py --asan        # 另外用 clang ASan/UBSan 再跑一次
    python3 tests/run.py --list        # 列出所有測試

一個測試 = 前置宣告 + 模板 + tests/<main>.main, 編譯在 tests/build/
模板用「章節/編號」找 (例如 "graph/01" 是 codes/Graph/01_*.cpp, 章節 = 資料夾名稱只留英文字母和數字, 不分大小寫),
改標題不影響
輸出裡的 bad=N / mismatches=N 全部是 0 才算通過
"""
import concurrent.futures
import glob
import os
import re
import shutil
import subprocess
import sys
import time

TESTS_DIR = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(TESTS_DIR)
BUILD = os.path.join(TESTS_DIR, "build")


def T(ref):
    """'graph/01' -> codes/Graph/01_*.* 的內容 (章節 = 資料夾名稱只留英文字母和數字, 不分大小寫)"""
    sec, num = ref.split("/")
    codes = os.path.join(ROOT, "codes")
    files = [f for d in os.listdir(codes) if re.sub(r"[^A-Za-z0-9]", "", d).lower() == sec.lower()
             for f in glob.glob(os.path.join(codes, d, num + "_*"))]
    if len(files) != 1:
        raise RuntimeError("找不到唯一的模板 %s: %s" % (ref, files))
    with open(files[0], encoding="utf-8") as f:
        return f.read()


def sub1(s, a, b):
    """把 s 裡唯一的 a 換成 b, 找不到就報錯 (模板改了要跟著改 wrapper)"""
    if s.count(a) != 1:
        raise RuntimeError("wrapper 找不到唯一的: %r" % a)
    return s.replace(a, b)


# ---------- 需要包裝的模板 (片段包成函式、main 改名...) ----------
def lichao():
    s = T("datastructure/08")
    i = s.index("\nauto add") + 1
    local = "\n".join(l for l in s[i:].split("\n") if not l.startswith("//Seg"))
    return s[:i], local  # 全域部分, 要貼進 main 的部分


def sos(superset):
    s = T("dynamicprogramming/03")
    if superset:
        s = sub1(s, "if (s & (1 << i))", "if (!(s & (1 << i)))")
    return ("int N, mask; long long A[1 << 12], F[1 << 12]; vector<int> subs;\n"
            "void sos() {\n" + s + "\n  subs.push_back(s);\n}\n")


def steiner():
    lines = T("dynamicprogramming/06").split("\n")
    body = [l for l in lines[1:] if not l.startswith("for (int i = K + 1; i <= N; i++) cout")]
    return lines[0] + "\nvoid steiner() {\n" + "\n".join(body) + "\n}\n"


def dual():
    return "void buildDual() {\n" + T("flowmatching/06") + "\n}\n"


def hpi_ld():  # 非整數座標用的版本: 把 __int128 換成 ld
    return T("geometry/23").replace("__int128", "ld")


def mec2():
    s = sub1(T("geometry/19"), "int main() {", "double solveMEC2() {")
    s, n = re.subn(r"\n[ \t]*// 半徑[^\n]*", "\n    return sqrt(checkx(xl));", s)
    if n != 1:
        raise RuntimeError("MEC2 wrapper: 找不到 // 半徑 那行")
    return s


def rot_sweep():  # 把 "// 在這裡做事" 那行換成呼叫 HOOK, 檢查每個事件
    s, n = re.subn(r"\n[ \t]*// 在這裡做事[^\n]*", "\n    HOOK(P, i, j, id, pos);", T("geometry/25"))
    if n != 1:
        raise RuntimeError("RotatingSweep wrapper: 找不到 // 在這裡做事 那行")
    return "void HOOK(const vector<Pt> &, int, int, vector<int> &, vector<int> &);\n" + s


def excrt():
    return sub1(T("math/06"), "int main() {", "int excrt_main() {")


def ksp():
    return ("int k; vector<long long> dis[10]; vector<pair<int, int>> E[10];\n"
            "priority_queue<pair<long long, int>, vector<pair<long long, int>>,"
            " greater<>> Q;\nvoid kth() {\n" + T("graph/03") + "\n}\n")


def fastio():  # 最後的使用示範是直接寫的程式碼, 包成 fastio_demo() 給測試呼叫
    s = T("basic/01")
    i = s.find("// 使用示範")
    if i < 0:
        raise RuntimeError("FastIO wrapper: 找不到 // 使用示範")
    return s[:i] + "void fastio_demo() {\n" + s[i:] + "}\n"


def ternary():
    s = sub1(T("other/01"), "int l = 1, r = 100;", "int l = lo, r = hi;")
    return ("long long ternary_l(int lo, int hi, const function<long long(int)> &cal) {\n"
            + s + "\n  return l;\n}\n")


def submask():  # 枚舉子集是一段迴圈, 包成 enumerate_submasks(n), 把每組 (mask, s) 記下來
    s = sub1(T("other/03"), "// 在這裡處理 (mask, s)", "got.push_back({mask, s});")
    return "void enumerate_submasks(int n) {\n" + s + "}\n"


def godcode():  # 自訂比較的 pq/sort/lambda 範例要在函式裡, 包成 cmp_demo(v, w), 回傳兩個 pq 的 top
    s = T("basic/02")
    s = s[s.index("mt19937 gen"):s.index("__builtin_popcountll")] + s[s.index("// pbds"):]
    i = s.index("priority_queue<int, vector<int>, Cmp> pq;")
    j = s.index("pq2(cmp);\n") + len("pq2(cmp);\n")
    return (s[:i] + s[j:] + "pair<int, int> cmp_demo(vector<int> &v, vector<int> &w) {\n" + s[i:j]
            + "  for (int x : {5, 1, 9}) pq.push(x);\n"
            "  for (int i = 0; i < (int)w.size(); i++) pq2.push(i);\n"
            "  return {pq.top(), pq2.top()};\n}\n")


def random_part():  # godcode 裡的亂數 (gen + randint), 不含 pbds 所以 clang 也能測
    s = T("basic/02")
    i = s.index("mt19937 gen")
    return s[i:s.index("\n}\n", i) + 3]


def pbds():
    s = T("basic/02")
    return s[s.index("// pbds"):]


def lca_parts():
    s = T("tree/03")
    i = s.index("int t = 0, tt = 0;")
    j = s.index("vector<int> fst(n), eul")
    return s[:i], s[i:j], s[j:]  # 第一版 (全域陣列), 第二版 (lambda), 第三版 (歐拉序列 + 稀疏表)


def lca1():
    return lca_parts()[0]


def lca2():
    return ("vector<int> lca2Test(int n, vector<vector<int>> &E, vector<pair<int, int>> qs) {\n"
            + lca_parts()[1] + "\n  vector<int> out2;\n"
            "  for (auto [x, y] : qs) out2.push_back(lca(x, y));\n  return out2;\n}\n")


def lca3():
    return ("vector<int> lca3Test(int n, vector<vector<int>> &E, vector<pair<int, int>> qs) {\n"
            + lca_parts()[2] + "\n  vector<int> out3;\n"
            "  for (auto [x, y] : qs) out3.push_back(lca(x, y));\n  return out3;\n}\n")


def hld_vtree():  # ops 測 HLD 套線段樹: {0, x, y, v} pathAdd, {1, x, y} pathQry, {2, x} subQry
    vt = T("tree/07")
    return ("struct HLDOut { vector<int> lcas; vector<vector<pair<int, int>>> paths;"
            " vector<vector<int>> vts; vector<int> dfn, sz, segAns; };\n"
            "HLDOut hldTest(int n, vector<vector<int>> &E, vector<pair<int, int>> qs,"
            " vector<vector<int>> keys, vector<array<int, 4>> ops) {\n" + T("tree/06") + "\n" + vt[:vt.index("//詢問")] +
            "\n  HLDOut o;\n  for (auto [x, y] : qs) o.lcas.push_back(lca(x, y)), o.paths.push_back(path(x, y));\n"
            "  for (auto &k : keys) o.vts.push_back(virTree(k));\n"
            "  for (auto [ty, a, b, w] : ops) {\n"
            "    if (ty == 0) pathAdd(a, b, w);\n"
            "    else o.segAns.push_back(ty == 1 ? pathQry(a, b) : subQry(a));\n  }\n"
            "  o.dfn = dfn; o.sz = sz; return o;\n}\n")


# ---------- 測試表 ----------
# 名稱: (前置宣告, [模板 "章節/編號" 或 wrapper 函式], 選項)
# 選項: main=用哪個 .main (預設同名), fp=關掉 FMA 合併 (幾何),
#       clang=False (用到 pbds 之類 libstdc++ 才有的東西, --asan 時跳過)
G = ["geometry/%02d" % i for i in range(31)]
FP = ["-ffp-contract=off"]  # ARM 會把 a*b-c*d 合成 FMA, x86 比賽機不會
MCMF = '#define TEST_INIT flow.init(n, s, t)\n#define TEST_SOLVE flow.%s\n#define NAME "%s"'
TESTS = {
    "fastio": ("", [fastio], {}),
    "godcode": ("", [godcode], {"clang": False}),
    "pbds": ("", [pbds], {"clang": False}),
    "random": ("", [random_part], {}),
    "dsu_bit_seg": ("", ["datastructure/01", "datastructure/02", "datastructure/05", "datastructure/09"], {}),
    "dyn_seg": ("const int MXN = 2005;", ["datastructure/06"], {}),
    "min_count_seg": ("const int MXN = 40;", ["datastructure/07"], {}),
    "lichao": ("", [lambda: lichao()[0]], {"sub": {"/*LICHAO_LOCAL*/": lambda: lichao()[1]}}),
    "bit2d": ("", ["datastructure/04"], {}),
    "sparse_table": ("const int MXN = 2005;", ["datastructure/03"], {}),
    "treap": ("const int MXN = 200005;", ["datastructure/10"], {}),
    "digit_dp": ("const int MXN_BIT = 20, PRE_NUM = 60;", ["dynamicprogramming/02"], {}),
    "p_median": ("int N, P, m; long long arr[20], d[20][20], dp[20][20]; int r[20][20];", ["dynamicprogramming/05"], {}),
    "sos_subset": ('#define MODE(x, s) (((x) & (s)) == (x))\n#define NAME "subset-sum + submask enum"',
                   [lambda: sos(False)], {"main": "sos"}),
    "sos_superset": ('#define MODE(x, s) (((x) & (s)) == (s))\n#define NAME "superset-sum (flipped condition)"',
                     [lambda: sos(True)], {"main": "sos"}),
    "steiner": ("const int MXN = 20, INF = 1e9; int N, K; vector<pair<int, int>> E[MXN];", [steiner], {}),
    "lis_knapsack": ("const int MXN = 2005;", ["dynamicprogramming/01", "dynamicprogramming/04"], {}),
    "dinic": ("const int MXN = 20;", ["flowmatching/02"], {}),
    "isap": ("", ["flowmatching/03"], {}),
    "km": ("const int MXN = 20; const long long INF = 1e18;", ["flowmatching/07"], {}),
    "hungarian": ("int lhs, match[20]; bool vis[20]; vector<int> edge[20];", ["flowmatching/01"], {}),
    "dual": ("int n, m, S, T; vector<vector<int>> A, B, C; vector<pair<int, int>> E[100];", [dual], {}),
    "mcmf": (MCMF % ("solve()", "MCMF(04)"), ["flowmatching/04"], {"main": "mcmf"}),
    "zkw": (MCMF % ("flow()", "zkw MCMF(05)"), ["flowmatching/05"], {"main": "mcmf"}),
    "geo_basic": ("", [G[1], G[2], G[3], G[7], G[8], G[4], G[5], G[10], G[9]], {"fp": True}),
    "circle_area": ("", [G[1], G[2], G[3], G[7], G[22], G[21]], {"fp": True}),
    "hpi": ("#define MODES 5", [G[1], G[2], G[4], G[23]], {"fp": True}),
    "hpi_ld": ("#define MODES 3", [G[1], G[2], G[4], hpi_ld], {"fp": True, "main": "hpi"}),
    "convex": ("", [G[1], G[2], G[12], G[24], G[14], G[16], G[6]], {"fp": True}),
    "mec": ("const int MXN = 20; const double EPS = 1e-9;", [G[1], G[2], G[3], G[4], G[11], G[18], mec2],
            {"fp": True}),
    "union_area": ("", [G[1], G[2], G[3], G[8], G[4], G[12], G[26], G[27]], {"fp": True}),
    "closest_pair": ("", [G[1], G[20]], {"fp": True}),
    "geo_more": ("", [G[1], G[2], G[4], G[12], G[5], G[16], G[6], G[11], G[13], G[15], G[17], rot_sweep],
                 {"fp": True}),
    "delaunay": ("", [G[1], G[2], G[4], hpi_ld, G[28]], {"fp": True}),
    "hull3d": ("", [G[1], G[2], G[12], G[29], G[30]], {"fp": True}),
    "scc": ("const int MXN = 20;", ["graph/08"], {}),
    "2sat": ("const int MXN = 2005;", ["graph/08", "graph/09"], {}),
    "graph_misc": ("const int MXN = 64, MAXN = 64;", ["graph/10", "graph/11", "graph/12", "graph/05", ksp],
                   {"clang": False}),  # 最大團用到 bitset::_Find_first (libstdc++ 才有)
    "mst": ("const int MXN = 2005;", ["graph/06", "graph/07"], {}),
    "spfa_diff": ("", ["graph/01", "graph/02"], {}),
    "johnson": ("", ["graph/01", "graph/04"], {}),
    "math": ("const int MXN = 1000000, N = 1000000;",
             ["math/08", "math/09", "math/10", excrt, "math/02", "math/11", "math/01", "math/05", "math/04"], {}),
    "sieve": ("", ["math/03"], {}),
    "gauss": ("", ["math/07"], {}),
    "cdq_debruijn_xorshift_ternary": ("const int MXN = 3005, N = 23;",
                                      ["other/08", "other/07", "other/04", ternary], {}),
    "mo": ("const int MXN = 2005;", ["other/06"], {}),
    "submask": ("vector<pair<int, int>> got;", [submask], {}),
    "frac_prog": ("", ["other/02"], {}),
    "parallel_bs": ("const int MXN = 2005;", ["other/09"], {}),
    "string": ("", ["string/%02d" % i for i in range(1, 9)], {}),
    "dsu_on_tree": ("const int MXN = 2005; vector<int> edge[MXN];", ["tree/05"], {}),
    "euler_tour": ("const int N = 2005; vector<int> g[N];", ["tree/01"], {}),
    "tree_flat": ("const int N = 2005; vector<int> g[N];", ["datastructure/02", "tree/01", "tree/02"], {}),
    "lca_hld_vtree": ("const int MAXN = 3005;", [lca1, lca2, lca3, "datastructure/05", hld_vtree], {}),
    "tree_hash": ("const int MXN = 2005; vector<int> E[MXN];", ["other/04", "tree/04"], {}),
}


def find_gxx():
    cands = [os.environ.get("CXX")] + ["g++-15", "g++-14", "g++-13", "g++-12", "g++-11", "g++"]
    for c in cands:
        if c and shutil.which(c):
            v = subprocess.run([c, "--version"], capture_output=True, text=True).stdout
            if "Free Software Foundation" in v:  # macOS 的 g++ 其實是 clang
                return c
    sys.exit("找不到 GCC (要有 bits/stdc++.h); 可以用 CXX=g++-14 指定")


def source(name):
    pre, srcs, opt = TESTS[name]
    parts = ["#include <bits/stdc++.h>\nusing namespace std;\n" + pre + "\n"]
    for s in srcs:
        parts.append((T(s) if isinstance(s, str) else s()) + "\n")
    with open(os.path.join(TESTS_DIR, opt.get("main", name) + ".main"), encoding="utf-8") as f:
        main = f.read()
    for k, v in opt.get("sub", {}).items():
        main = sub1(main, k, v())
    return "".join(parts) + main


def run_one(name, compiler, flags, tag):
    opt = TESTS[name][2]
    out_dir = os.path.join(BUILD, tag)
    os.makedirs(out_dir, exist_ok=True)
    cpp = os.path.join(out_dir, name + ".cpp")
    exe = os.path.join(out_dir, name)
    try:
        code = source(name)
    except RuntimeError as e:
        return name, False, "wrapper 錯誤: %s" % e, 0
    with open(cpp, "w", encoding="utf-8") as f:
        f.write(code)
    cmd = [compiler, "-std=c++17", "-I", TESTS_DIR] + flags + (FP if opt.get("fp") else []) + [cpp, "-o", exe]
    r = subprocess.run(cmd, capture_output=True, text=True)
    if r.returncode != 0:
        err = [l for l in r.stderr.split("\n") if "error" in l][:3]
        return name, False, "編譯失敗:\n      " + "\n      ".join(err), 0
    t0 = time.time()
    try:
        p = subprocess.run([exe], capture_output=True, text=True, cwd=out_dir, timeout=1200)
    except subprocess.TimeoutExpired:
        return name, False, "超時", time.time() - t0
    out = p.stdout + p.stderr
    bads = [int(x) for x in re.findall(r"(?:bad|mismatches)\s*=\s*(\d+)", out)]
    ok = p.returncode == 0 and bads and not any(bads)
    lines = [l.strip() for l in out.split("\n") if re.search(r"(?:bad|mismatches)\s*=", l)]
    if not ok and not lines:
        lines = [l for l in out.split("\n") if l.strip()][-5:]
    if p.returncode != 0:
        lines.append("exit code %d" % p.returncode)
    return name, ok, "\n      ".join(lines), time.time() - t0


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    if "--list" in sys.argv:
        print("\n".join(TESTS))
        return
    names = args or list(TESTS)
    for n in names:
        if n not in TESTS:
            sys.exit("沒有這個測試: %s (--list 看全部)" % n)
    gxx = find_gxx()
    runs = [(gxx, ["-O2", "-Wall", "-Wextra", "-Wshadow", "-D_GLIBCXX_DEBUG"], "gcc", names)]
    if "--asan" in sys.argv:
        clang = shutil.which("clang++") or sys.exit("--asan 需要 clang++")
        flags = ["-O1", "-g", "-w", "-fsanitize=address,undefined", "-fno-sanitize-recover=undefined"]
        probe = subprocess.run([clang, "-x", "c++", "-std=c++17", "-fsyntax-only", "-"],
                               input="#include <ciso646>\n#ifndef _LIBCPP_VERSION\n#error\n#endif\n",
                               capture_output=True, text=True)
        if probe.returncode == 0:  # libc++: 沒有 bits/stdc++.h 和 __lg, 用 shim 補
            flags += ["-I", os.path.join(TESTS_DIR, "shim")]
        runs.append((clang, flags, "asan", [n for n in names if TESTS[n][2].get("clang", True)]))
    failed = []
    for compiler, flags, tag, todo in runs:
        print("== %s (%s): %d 個測試" % (tag, os.path.basename(compiler), len(todo)), flush=True)
        with concurrent.futures.ThreadPoolExecutor(max_workers=os.cpu_count() or 4) as ex:
            futs = [ex.submit(run_one, n, compiler, flags, tag) for n in todo]
            for fu in concurrent.futures.as_completed(futs):
                name, ok, msg, sec = fu.result()
                print("%s %-30s %6.1fs\n      %s" % ("PASS" if ok else "FAIL", name, sec, msg), flush=True)
                if not ok:
                    failed.append("%s/%s" % (tag, name))
    print("\n全部通過" if not failed else "\n失敗: " + ", ".join(failed))
    sys.exit(1 if failed else 0)


if __name__ == "__main__":
    main()
