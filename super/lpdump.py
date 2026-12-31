# Minimal Android dynamic-partition (LP metadata) reader: list partitions, extract one.
import struct, sys
f = open(sys.argv[1], "rb")
f.seek(4096)
geo = f.read(4096)
assert struct.unpack_from("<I", geo, 0)[0] == 0x616c4467, "no LP geometry"
mmax, slots = struct.unpack_from("<II", geo, 4 + 4 + 32)
f.seek(4096 + 4096 * 2)  # primary metadata, slot 0
hdr = f.read(256)
magic, major, minor, hsize = struct.unpack_from("<IHHI", hdr, 0)
assert magic == 0x414c5030, hex(magic)
off = 4 + 2 + 2 + 4 + 32
tables_size, = struct.unpack_from("<I", hdr, off); off += 4 + 32
desc = [struct.unpack_from("<III", hdr, off + 12 * i) for i in range(4)]
f.seek(4096 + 4096 * 2 + hsize)
tables = f.read(tables_size)
po, pn, ps = desc[0]; eo, en, es = desc[1]
exts = [struct.unpack_from("<QIQI", tables, eo + i * es) for i in range(en)]
parts = {}
for i in range(pn):
    b = tables[po + i * ps: po + (i + 1) * ps]
    name = b[:36].split(b"\0")[0].decode()
    attrs, first, num, grp = struct.unpack_from("<IIII", b, 36)
    parts[name] = exts[first:first + num]
    print(name, sum(e[0] for e in exts[first:first + num]) * 512, [(e[2] * 512, e[0] * 512) for e in exts[first:first + num]])
if len(sys.argv) > 3:
    with open(sys.argv[3], "wb") as o:
        for nsec, ttype, tdata, src in parts[sys.argv[2]]:
            assert ttype == 0
            f.seek(tdata * 512); left = nsec * 512
            while left:
                chunk = f.read(min(left, 1 << 24)); o.write(chunk); left -= len(chunk)
