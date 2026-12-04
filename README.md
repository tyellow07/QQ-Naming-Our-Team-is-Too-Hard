# QQ Naming Our Team is Too Hard - Codebook

[![Build Codebook](https://github.com/tyellow07/QQ-Naming-Our-Team-is-Too-Hard/actions/workflows/build-codebook.yml/badge.svg?branch=main)](https://github.com/tyellow07/QQ-Naming-Our-Team-is-Too-Hard/actions/workflows/build-codebook.yml)

最新版 PDF：[codebook branch / Codebook.pdf](https://github.com/tyellow07/QQ-Naming-Our-Team-is-Too-Hard/blob/codebook/Codebook.pdf)

每次 push 到 `main`，GitHub Action 會自動編譯並把 `Codebook.pdf` 推到 `codebook` branch（也可以在 Actions 頁面下載 artifact，或手動 Run workflow）。

## 本地編譯

需要 `python3` 和 `xelatex`（TeX Live / MacTeX / MiKTeX）。

```bash
python3 build.py
```

第一次會自動下載字型到 `fonts/`（Ubuntu Mono、Noto Sans CJK TC）。

## 目錄結構

| 路徑 | 用途 |
| --- | --- |
| `Codebook-setup.tex` | 學校、隊名、欄數、橫/直版、字型、程式碼樣式 |
| `Codebook.tex` | 主文件 |
| `build.py` | `SECTION_ORDER` 設定大章節排序，產生 `list.tex` 並編譯 |
| `codes/<章節>/` | 所有程式碼 |

- 支援 `.cpp`、`.py`、`.tex`、`.sh`、`.bat` 和沒有副檔名的純文字檔（例如 `vimrc`）
- 檔名開頭的 `01_` 這種數字前綴用來排序，標題會自動拿掉
- 新增章節：在 `codes/` 開新資料夾，並把名稱加進 `build.py` 的 `SECTION_ORDER`

## 規定提醒

- 25 頁單面 A4
- 學校名稱、隊名、頁碼要在每一頁右上角

## Credits

- 模板參考 [Jinkela-Xiao-Zuan-Feng-Mountaineer/Codebook](https://github.com/Jinkela-Xiao-Zuan-Feng-Mountaineer/Codebook)
- GitHub Action 參考 [brianbbsu/8BQube](https://github.com/brianbbsu/8BQube)
- 程式碼來自 [asd7766zxc/Miaotomata_CodeBook](https://github.com/asd7766zxc/Miaotomata_CodeBook)
