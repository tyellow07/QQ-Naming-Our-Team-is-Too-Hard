# 自動編譯

每次 push 到 `main`，GitHub Action 會自動編譯並把 `Codebook.pdf` 推到 `codebook` branch。每次 workflow run 的 artifact 也可以下載 PDF，或在 Actions 頁面手動 Run workflow。

另一個 workflow（Test Templates）會用 g++ 跑 `tests/run.py`（見下面的「測試」）。有模板測試失敗會顯示紅叉，但不影響 PDF。

# 本地編譯

需要 `python3` 和 `xelatex`（TeX Live / MacTeX / MiKTeX）。

```bash
python3 build.py
```

第一次會自動下載字型到 `fonts/`（Ubuntu Mono、Noto Sans CJK TC）。

# 目錄結構

| 路徑 | 用途 |
| --- | --- |
| `Codebook-setup.tex` | 學校、隊名、總頁數、欄數、橫/直版、字型、程式碼樣式 |
| `Codebook.tex` | 主文件 |
| `build.py` | `SECTION_ORDER` 設定大章節排序，產生 `list.tex` 並編譯 |
| `codes/<章節>/` | 所有程式碼 |
| `tests/` | 模板的對拍測試，見下面 |
| `.gitignore` | 白名單：只追蹤列出的檔案，新增頂層檔案要加進去 |

- 支援 `.cpp`、`.py`、`.tex`、`.sh`、`.bat` 和沒有副檔名的純文字檔（例如 `vimrc`）
- 檔名開頭的 `01_` 這種數字前綴用來排序，標題會自動拿掉
- 檔名 = 英文 + 中文，例如 `05_HLD輕重鏈剖分.cpp` 的標題是「HLD 輕重鏈剖分」(中英之間的空格 xeCJK 會自動加)；英文有好幾個字就用空格分開，例如 `03_Segment Tree線段樹.cpp`
- 章節資料夾只寫英文（大標題不寫中文），字首大寫，例如 `codes/Dynamic Programming/`；資料夾名稱不能有 `/`，要斜線就用長得一樣的 `∕`（U+2215），標題會印成真正的 `/`（例如 `codes/Flow∕Matching/`）
- 程式碼一律 2 格縮排，不用 tab（vimrc 裡的 `sw=4` 是比賽時打字用的設定，不受影響）
- `if`/`for`/`while` 和 `(` 之間、`)` 和 `{` 之間都要空格，區塊的 `{` 前面一定有空格，單行區塊寫成 `{ return x; }`；大括號初始化（`Pt{x, y}`、`push_back({u, v})`）不用加
- 二元運算子（`+`、`*`、`<`、`<<`、`&&`、`=`、`==`、`+=`、`? :` 等）前後都要空格，`,` 和 `;` 後面要空格（`for (;;)` 除外）；單元運算子（`-x`、`*p`、`&x`、`!x`、`i++`）、指標和參考的 `*` `&`、模板的 `<>` 不加
- 新增章節：在 `codes/` 開新資料夾，並把名稱加進 `build.py` 的 `SECTION_ORDER`
- 程式碼後面不足 `\TotalPages` 頁的部分會自動補方格紙

# 測試

每個模板都和暴力解（或另一種寫法）比對大量隨機資料，需要 GCC（macOS：`brew install gcc`）。

```bash
python3 tests/run.py             # 全部，g++ 加 -D_GLIBCXX_DEBUG
python3 tests/run.py hpi string  # 只跑指定的
python3 tests/run.py --asan      # 另外用 clang 的 ASan/UBSan 再跑一次
python3 tests/run.py --list      # 列出所有測試
```

- 一個測試 = 前置宣告 + 模板 + `tests/<名稱>.main`，對應關係寫在 `tests/run.py` 的 `TESTS`
- 模板用「章節的英文/編號」找（章節名稱只看英文字母和數字、不分大小寫，例如 `graph/01` 是 `codes/Graph/01_*`，`flowmatching/02` 是 `codes/Flow∕Matching/02_*`），改標題的中文不用改測試；改了編號要改 `TESTS`
- 片段型的模板（要貼在 main 裡的 lambda 之類）由 `run.py` 包成函式再測
- 輸出的 `bad=` 全部是 0 才算通過，編譯結果在 `tests/build/`（不會被 git 追蹤）
- 幾何測試加 `-ffp-contract=off`：ARM（Apple Silicon）會把 `a*b - c*d` 合成 FMA，比賽用的 x86 不會
- 沒有自動測的：`vimrc`、對拍腳本、最小字典序（只是觀念）、`.tex` 筆記
