# Build a minimal Android DTBO image: one empty overlay per stock board-id entry.
import struct, subprocess, sys, tempfile, os
board_ids = [0xf8, 0x00, 0xf3, 0xf7, 0xf2, 0xf4, 0xf9, 0xf5, 0xf6, 0xf1]  # same order as stock dtbo
out = sys.argv[1]
blobs = []
for rev in board_ids:
    src = "/dts-v1/;\n/ {\n\tqcom,board-id = <0x0b 0x%02x>;\n\t__fixups__ {};\n};\n" % rev
    with tempfile.NamedTemporaryFile("w", suffix=".dts", delete=False) as f:
        f.write(src); p = f.name
    blobs.append(subprocess.check_output(["dtc", "-q", "-I", "dts", "-O", "dtb", "-b", "0", "-@", p])); os.unlink(p)
HDR, ENT, PAGE = 32, 32, 2048
off = HDR + ENT * len(blobs)
entries, data = b"", b""
for b in blobs:
    entries += struct.pack(">IIII4I", len(b), off + len(data), 0, 0, 0, 0, 0, 0)
    data += b
total = HDR + len(entries) + len(data)
hdr = struct.pack(">8I", 0xd7b7ab1e, total, HDR, ENT, len(blobs), HDR, PAGE, 0)
open(out, "wb").write(hdr + entries + data)
print(out, total, "bytes,", len(blobs), "entries")
