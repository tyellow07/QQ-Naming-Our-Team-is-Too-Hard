#!/usr/bin/env python3
"""Build the codebook.

    python3 build.py            # 產生 list.tex 並用 xelatex 編譯出 Codebook.pdf
    python3 build.py --no-compile  # 只產生 list.tex 並下載字型 (給 GitHub Action 用)

codes/<章節>/<檔名>：
  * 章節順序由下面的 SECTION_ORDER 決定，沒列到的章節會依字母順序排在最後
  * 資料夾名稱不能有 "/"，要斜線就用長得一樣的 "∕" (U+2215)，標題會印成真正的 "/"
  * 檔名開頭可以加 "01_" 這種數字前綴控制章節內的順序，標題會自動拿掉前綴
  * 和程式碼同名的 .tex (例如 09_2SAT.cpp 和 09_2SAT.tex) 是它的筆記，
    會接在程式碼下面，不另外開標題
"""
import os
import re
import subprocess
import sys
import urllib.request
import zipfile
from io import BytesIO

ROOT = os.path.dirname(os.path.abspath(__file__))
CODES = os.path.join(ROOT, "codes")
FONTS = os.path.join(ROOT, "fonts")

# 大章節排序
SECTION_ORDER = [
    "Basic",
    "Data Structure",
    "Dynamic Programming",
    "Graph",
    "Tree",
    "Flow∕Matching",
    "Geometry",
    "Math",
    "String",
    "Other",
]

# 副檔名 -> Codebook-setup.tex 裡的指令
COMMAND = {
    ".cpp": "includecpp",
    ".py": "includepy",
    ".tex": "includetex",
    ".sh": "includetext",
    ".bat": "includetext",
    "": "includetext",  # vimrc 之類沒有副檔名的檔案
}

FONT_FILES = {
    "UbuntuMono-R.ttf": None,
    "UbuntuMono-B.ttf": None,
    "UbuntuMono-RI.ttf": None,
    "NotoSansCJKtc-Regular.otf":
        "https://github.com/notofonts/noto-cjk/raw/main/Sans/OTF/TraditionalChinese/NotoSansCJKtc-Regular.otf",
    "NotoSansCJKtc-Bold.otf":
        "https://github.com/notofonts/noto-cjk/raw/main/Sans/OTF/TraditionalChinese/NotoSansCJKtc-Bold.otf",
}
UBUNTU_ZIP = "https://assets.ubuntu.com/v1/0cef8205-ubuntu-font-family-0.83.zip"


def download_fonts():
    os.makedirs(FONTS, exist_ok=True)
    missing = [f for f in FONT_FILES if not os.path.exists(os.path.join(FONTS, f))]
    if not missing:
        return
    print("[*] Downloading fonts:", ", ".join(missing))
    if any(FONT_FILES[f] is None for f in missing):
        data = urllib.request.urlopen(UBUNTU_ZIP).read()
        with zipfile.ZipFile(BytesIO(data)) as z:
            for info in z.infolist():
                name = os.path.basename(info.filename)
                if name in missing and "__MACOSX" not in info.filename:
                    with open(os.path.join(FONTS, name), "wb") as out:
                        out.write(z.read(info))
    for f in missing:
        if FONT_FILES[f] is not None:
            urllib.request.urlretrieve(FONT_FILES[f], os.path.join(FONTS, f))


def tex_escape(s):
    for a, b in [("\\", "\\textbackslash{}"), ("&", "\\&"), ("%", "\\%"),
                 ("$", "\\$"), ("#", "\\#"), ("_", "\\_"), ("{", "\\{"),
                 ("}", "\\}"), ("~", "\\textasciitilde{}"), ("^", "\\^{}")]:
        s = s.replace(a, b)
    return s


def strip_prefix(name):
    return re.sub(r"^\d+_", "", name)


def section_key(name):
    if name in SECTION_ORDER:
        return (0, SECTION_ORDER.index(name), "")
    return (1, 0, name.lower())


def generate_list():
    sections = sorted(
        (d for d in os.listdir(CODES) if os.path.isdir(os.path.join(CODES, d))),
        key=section_key)
    count = 0
    with open(os.path.join(ROOT, "list.tex"), "w", encoding="utf-8") as out:
        for sec in sections:
            files = sorted(f for f in os.listdir(os.path.join(CODES, sec))
                           if not f.startswith("."))
            code_names = {os.path.splitext(f)[0] for f in files
                          if os.path.splitext(f)[1] in COMMAND
                          and not f.endswith(".tex")}
            entries = []
            for f in files:
                name, ext = os.path.splitext(f)
                if ext not in COMMAND:
                    print("    skip", os.path.join(sec, f))
                    continue
                if ext == ".tex" and name in code_names:
                    continue  # 程式碼的筆記, 下面會接在程式碼後面
                title = strip_prefix(name if ext in (".cpp", ".tex") else f)
                entries.append((COMMAND[ext], title, f))
                if ext != ".tex" and name + ".tex" in files:
                    entries.append(("includenote", None, name + ".tex"))
            if not entries:
                continue
            out.write("\\section{%s}\n" % tex_escape(strip_prefix(sec).replace("\u2215", "/")))
            for cmd, title, f in entries:
                path = "codes/%s/%s" % (sec, f)
                if title is None:
                    out.write("  \\%s{%s}\n" % (cmd, path))
                else:
                    out.write("  \\%s{%s}{%s}\n" % (cmd, tex_escape(title), path))
                count += 1
    print("[*] list.tex: %d sections, %d files" % (len(sections), count))


def compile_pdf():
    cmd = ["xelatex", "-interaction=nonstopmode", "-halt-on-error", "Codebook.tex"]
    for _ in range(2):  # 第二次才會有正確的目錄
        r = subprocess.run(cmd, cwd=ROOT, stdout=subprocess.DEVNULL)
        if r.returncode != 0:
            sys.exit("xelatex failed, see Codebook.log")
    print("[*] Done: Codebook.pdf")


if __name__ == "__main__":
    generate_list()
    download_fonts()
    if "--no-compile" not in sys.argv:
        compile_pdf()
