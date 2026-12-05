# ARNO OS build 2.8 - ONE Colab cell. Run it, upload the files when asked, download the .bin files at the end.
import os, glob, shutil, subprocess, sys
from google.colab import files

def run(cmd, **k):
    print("$", " ".join(cmd)); r = subprocess.run(cmd, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, **k)
    out = r.stdout or ""
    if r.returncode:
        L = out.splitlines()
        err = [l for l in L if "error" in l.lower() or "Error" in l or "undefined" in l.lower()]
        print("\n===== BUILD FAILED - copy everything below this line and send it =====")
        print("\n".join(err[:40] if err else L[-60:]))
        print("===== END =====")
        raise SystemExit("FAILED: " + " ".join(cmd))
    print("\n".join(out.splitlines()[-3:]))

run([sys.executable, "-m", "pip", "install", "-q", "platformio", "esptool", "pillow"])
W = "/content/arno"; shutil.rmtree(W, ignore_errors=True); os.makedirs(W); os.chdir(W)
print("\nUPLOAD these files together:\n  arno_os.ino  faces.h  screens.h  types.h  webui.h  platformio.ini  gif2h.py  + GIFs: Transformer (giphy (1).gif), The Bird (name has 'bird'), Glitch.gif, LIB.gif, Ultra_.gif (all optional)\n")
for n, b in files.upload().items(): open(os.path.join(W, n), "wb").write(b)
for need in ("arno_os.ino", "faces.h", "screens.h", "types.h", "webui.h", "platformio.ini"):
    if not os.path.exists(need): raise SystemExit("MISSING FILE: " + need)

gifs = sorted(f for f in os.listdir(".") if f.lower().endswith(".gif"))
def pick(test):
    for g in gifs:
        if test(os.path.splitext(g)[0].lower()): return g
named = {2: pick(lambda s: "glitch" in s), 3: pick(lambda s: s == "lib" or s.startswith("lib")), 4: pick(lambda s: "ultra" in s)}
rest = [g for g in gifs if g not in named.values()]
tr = next((g for g in rest if "(1)" in g or " 1." in g), None)                     # your Transformer file: giphy (1).gif
bd = next((g for g in rest if "bird" in g.lower() and g != tr), None)               # any file with "bird" in its name = The Bird
if tr is None: tr = next((g for g in rest if g != bd), None)
if bd is None: bd = next((g for g in rest if g != tr), None)                         # otherwise the other GIF = The Bird
SL = ((0, tr, "bootlogo.h", "Transformer"), (1, bd, "bootlogo2.h", "The Bird"), (2, named[2], "bootlogo3.h", "Glitch"), (3, named[3], "bootlogo4.h", "LIB"), (4, named[4], "bootlogo5.h", "Ultra"))
if os.path.exists("gif2h.py"):
    for slot, gf, out, nm in SL:
        if gf:
            print("Boot animation %d (%s) <- %s" % (slot, nm, gf))
            run([sys.executable, "gif2h.py", gf, "--slot", str(slot), "--out", out, "--preview", "boot_preview%d.png" % slot])
        else: print("Boot animation %s: no GIF uploaded -> skipped (the built-in 'Arno Pulse' needs no file)" % nm)
else:
    print("gif2h.py not uploaded -> only the built-in 'Arno Pulse' boot animation is available.")

run([sys.executable, "-m", "platformio", "run"])
B = ".pio/build/supermini"
boot = glob.glob(os.path.expanduser("~/.platformio/packages/framework-arduinoespressif32*/tools/partitions/boot_app0.bin"))[0]
args = ["--chip", "esp32c3", "merge_bin", "-o", "ARNO_OS_full.bin", "--flash_mode", "dio", "--flash_size", "4MB",
        "0x0", B + "/bootloader.bin", "0x8000", B + "/partitions.bin", "0xe000", boot, "0x10000", B + "/firmware.bin"]
if subprocess.run([sys.executable, "-m", "esptool"] + args).returncode:
    run([sys.executable, "-m", "esptool"] + [a.replace("merge_bin", "merge-bin") for a in args])
shutil.copy(B + "/firmware.bin", "ARNO_OS_update.bin")
print("\nDONE.  ARNO_OS_full.bin = flash at 0x0 with esptool-js (first time).   ARNO_OS_update.bin = for WiFi OTA update.")
import zipfile
with zipfile.ZipFile("ARNO_OS_bins.zip", "w", zipfile.ZIP_DEFLATED) as z:
    for n in ["ARNO_OS_full.bin", "ARNO_OS_update.bin"] + ["boot_preview%d.png" % k for k in range(5)]:
        if os.path.exists(n): z.write(n)
print("\nFiles are in /content/arno  (left side: folder icon > arno).  If the download does not start, right-click the file there > Download.")
files.download("ARNO_OS_bins.zip")   # ONE download (browsers block several at once): zip with both .bin files + the boot previews
