# 自動編譯

每次 push 到 `main`，GitHub Action 會自動編譯並把 `Codebook.pdf` 推到 `codebook` branch。每次 workflow run 的 artifact 也可以下載 PDF，或在 Actions 頁面手動 Run workflow。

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
| `.gitignore` | 白名單：只追蹤列出的檔案，新增頂層檔案要加進去 |

- 支援 `.cpp`、`.py`、`.tex`、`.sh`、`.bat` 和沒有副檔名的純文字檔（例如 `vimrc`）
- 檔名開頭的 `01_` 這種數字前綴用來排序，標題會自動拿掉
- 新增章節：在 `codes/` 開新資料夾，並把名稱加進 `build.py` 的 `SECTION_ORDER`
- 程式碼後面不足 `\TotalPages` 頁的部分會自動補方格紙
