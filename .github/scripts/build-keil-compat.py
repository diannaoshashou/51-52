import ast
import hashlib
import io
import os
from pathlib import Path
import subprocess
import tempfile
import urllib.request
import zipfile

PIN = "ef7528b5c94d34e1d9add18b523be1a0bfb9724a"
DEST = Path.cwd() / "Keil汉化" / "keil-zh-win7-win10.zip"

LAUNCHER = r'''# -*- coding: utf-8 -*-
import contextlib
import io
import json
import os
from pathlib import Path
import sys
import tempfile
import traceback

ROOT = Path(__file__).resolve().parent
sys.path.insert(0, str(ROOT))
os.chdir(str(ROOT))

def show(message):
    # Guarantee ASCII even for Unicode paths and upstream error messages.
    print(str(message).encode("ascii", "backslashreplace").decode("ascii"))

def main():
    import build_patch
    if "--self-test" in sys.argv:
        catalog = build_patch.load_catalog(build_patch.DEFAULT_CATALOG)
        assert catalog["translations"]["string_table"]
        show("Runtime and catalog OK: Python " + sys.version.split()[0])
        return 0
    args = sys.argv[1:]
    mode = args.pop(0) if args else "preview"
    if mode not in ("preview", "install", "restore"):
        show("Usage: preview.cmd / install.cmd / restore.cmd [--target PATH]")
        return 2
    if args and (len(args) != 2 or args[0] != "--target"):
        show("Only --target PATH is supported.")
        return 2
    logdir = Path(tempfile.mkdtemp(prefix="keil-zh-"))
    report = logdir / "report.json"
    capture = io.StringIO()
    show("Keil Chinese Patch | " + {"preview":"CHECK","install":"INSTALL","restore":"RESTORE"}[mode])
    show("Python: " + sys.version.split()[0])
    sys.argv = [str(ROOT / "build_patch.py")] + args + ["--report", str(report)]
    if mode == "preview":
        sys.argv.append("--dry-run")
    elif mode == "restore":
        sys.argv.append("--restore")
    rc = 0
    with contextlib.redirect_stdout(capture), contextlib.redirect_stderr(capture):
        try:
            rc = build_patch.main()
        except SystemExit as exc:
            if exc.code is None:
                rc = 0
            elif isinstance(exc.code, int):
                rc = exc.code
            else:
                print(str(exc.code))
                rc = 1
        except Exception:
            traceback.print_exc()
            rc = 1
    log = logdir / "detail.log"
    details = capture.getvalue()
    log.write_text(details, encoding="utf-8")
    if report.is_file():
        data = json.loads(report.read_text(encoding="utf-8"))
        show("Keil version: " + data["target_version"])
        show("Match: {:.2%} ({}/{})".format(data["coverage"]["ratio"], data["coverage"]["matched"], data["coverage"]["total"]))
        if rc == 0 and data["compatibility"]["accepted"]:
            show("[OK] Compatible. No files changed." if mode == "preview" else "[OK] Chinese patch installed. Reopen Keil.")
            if mode == "install":
                show("Original backup: " + str(data.get("backup", "")))
        elif rc == 2:
            show("[FAIL] Compatibility check failed. No files changed.")
    elif rc == 0 and mode == "restore":
        if "\u8fd8\u539f\u539f\u7248" in details and "\u5df2\u4ece" in details:
            show("[OK] Original English executable restored. Reopen Keil.")
        elif "\u6ca1\u6709\u53d1\u73b0\u6c49\u5316\u75d5\u8ff9" in details:
            show("[INFO] No backup or Chinese copy found. Nothing to restore.")
        else:
            show("[INFO] Restore finished. Check detail.log for the result.")
        if "\u8b66\u544a" in details:
            show("[WARN] Some files could not be removed. See detail.log.")
    if rc != 0:
        if rc != 2:
            show("[FAIL] Operation failed. Close Keil and check the path and permissions.")
            show("If needed, right-click the script and select Run as administrator.")
        show("See detail.log for the original error.")
    show("Log: " + str(log))
    return rc

if __name__ == "__main__":
    if hasattr(sys.stdout, "reconfigure"):
        sys.stdout.reconfigure(encoding="ascii", errors="backslashreplace")
        sys.stderr.reconfigure(encoding="ascii", errors="backslashreplace")
    sys.exit(main())
'''

RUN = r'''@echo off
setlocal DisableDelayedExpansion
cd /d "%~dp0"
set "PYEXE=%~dp0tools\python\python.exe"
ver | findstr /L /C:"6.1." /C:"6.2." /C:"6.3." >nul
if not errorlevel 1 goto legacy
if /i "%PROCESSOR_ARCHITECTURE%"=="x86" if not defined PROCESSOR_ARCHITEW6432 goto legacy
if not exist "%PYEXE%" goto legacy
goto launch
:legacy
set "PYEXE=%~dp0tools\python38\python.exe"
:launch
if not exist "%PYEXE%" goto missing
"%PYEXE%" "%~dp0launcher.py" %*
set "RC=%ERRORLEVEL%"
goto finish
:missing
echo [ERROR] Python runtime missing. Extract the whole ZIP.
set "RC=1"
:finish
if not "%RC%"=="0" echo Exit code: %RC%
if defined KEIL_ZH_NO_PAUSE goto done
echo.
pause
:done
exit /b %RC%
'''

def fetch(url):
    req = urllib.request.Request(url, headers={"User-Agent":"keil-zh-compat-builder"})
    with urllib.request.urlopen(req, timeout=90) as r:
        return r.read()

def batch(path, content):
    path.write_bytes(content.replace("\r\n","\n").replace("\n","\r\n").encode("ascii"))

def wrapper(mode, nested=False):
    prefix = "%~dp0..\\" if nested else "%~dp0"
    return '@echo off\ncall "' + prefix + 'run.cmd" ' + mode + ' %*\nexit /b %errorlevel%\n'

with tempfile.TemporaryDirectory() as tmp:
    work = Path(tmp)
    source = fetch("https://codeload.github.com/cddd-yin/keil-zh/zip/" + PIN)
    with zipfile.ZipFile(io.BytesIO(source)) as z:
        assert z.testzip() is None
        z.extractall(work)
    src = next(work.glob("keil-zh-*"))
    assert (src / "LICENSE").is_file()
    assert (src / "tools/python/python.exe").is_file()
    old = fetch("https://www.python.org/ftp/python/3.8.10/python-3.8.10-embed-win32.zip")
    assert hashlib.md5(old).hexdigest() == "659adf421e90fba0f56a9631f79e70fb", "Python download checksum mismatch"
    legacy = src / "tools/python38"
    legacy.mkdir()
    with zipfile.ZipFile(io.BytesIO(old)) as z:
        assert z.testzip() is None
        z.extractall(legacy)
    (src / "launcher.py").write_text(LAUNCHER, encoding="utf-8")
    batch(src / "run.cmd", RUN)
    for mode, name, cn, sub in [
        ("install","install.cmd","一键安装汉化.bat","生成中文版.cmd"),
        ("preview","preview.cmd","一键预览匹配.bat","预览匹配.cmd"),
        ("restore","restore.cmd","一键还原英文.bat","还原英文.cmd"),
    ]:
        batch(src / name, wrapper(mode))
        batch(src / cn, wrapper(mode))
        batch(src / "工具" / sub, wrapper(mode, True))
    (src / "使用说明-兼容版.txt").write_text("""Keil µVision 5.x 简体中文兼容包
上游：https://github.com/cddd-yin/keil-zh
上游提交：""" + PIN + """
保留原作者 LICENSE（MIT）及 Python 运行环境各自许可证。
先关闭 Keil，双击 preview.cmd 检查匹配率；通过后双击 install.cmd。
如权限不足，右键以管理员身份运行。restore.cmd 恢复英文。
纯 CMD 可执行，不依赖 PowerShell，也无需安装 Python。
可在 CMD 或 PowerShell 中指定：install.cmd --target "D:\\Keil_v5\\UV4\\UV4.exe"
Win7 SP1 自动使用官方 Python 3.8.10 32位便携版；32位 Win10 同样走此分支。
Win7 需要 KB2533623 或其替代更新，以及 Universal CRT（KB2999226 或替代更新）。
旧系统或 Python 3.8 已停止安全维护，仅建议用于离线教学。
匹配阈值保留 70%，原版自动备份，未匹配的词条保留英文。
终端提示统一使用纯 ASCII 英文，不切换 CMD 代码页；Keil 界面仍为中文。
[OK] 表示成功，[FAIL] 表示失败，[INFO] 表示提示，[WARN] 表示警告。
完整 UTF-8 日志保存在终端显示的 detail.log 路径（非 ASCII 路径字符以转义形式显示）。
不包含 Keil 本体、许可证或破解程序。修改资源会使原厂数字签名失效。
未在实际 Win7 / Win10 Keil 安装上进行验证，不保证所有版本可用。
""", encoding="utf-8-sig")
    for f in [src / "build_patch.py",src / "launcher.py",*sorted((src / "tools").glob("*.py"))]:
        ast.parse(f.read_text(encoding="utf-8-sig"), filename=str(f), feature_version=(3,8))
    for runtime in [src / "tools/python/python.exe",legacy / "python.exe"]:
        check = subprocess.run([str(runtime),str(src / "launcher.py"),"--self-test"], cwd=src, check=True, capture_output=True)
        check.stdout.decode("ascii")
        check.stderr.decode("ascii")
        print(check.stdout.decode("ascii").strip())
        bad = subprocess.run([str(runtime),str(src / "launcher.py"),"preview","--target",str(work / "missing-测试.exe")], cwd=src, capture_output=True)
        assert bad.returncode != 0
        assert "[FAIL]" in bad.stdout.decode("ascii")
        bad.stderr.decode("ascii")
    env = dict(os.environ, KEIL_ZH_NO_PAUSE="1")
    subprocess.run(["cmd.exe","/d","/c","preview.cmd","--self-test"], cwd=src, env=env, check=True)
    DEST.parent.mkdir(parents=True,exist_ok=True)
    with zipfile.ZipFile(DEST,"w",zipfile.ZIP_DEFLATED,compresslevel=6) as z:
        for f in sorted(src.rglob("*")):
            if f.is_file() and "__pycache__" not in f.parts and f.suffix != ".pyc":
                z.write(f, "keil-zh-compat/" + f.relative_to(src).as_posix())
    with zipfile.ZipFile(DEST) as z:
        assert z.testzip() is None
        print("Package verified:",len(z.namelist()),"files",DEST.stat().st_size,"bytes")
    (DEST.parent / "SHA256.txt").write_text(hashlib.sha256(DEST.read_bytes()).hexdigest()+"  "+DEST.name+"\n",encoding="utf-8")
