import struct,sys,os
def split_dtbs(data):
    out=[];i=0
    while True:
        j=data.find(b'\xd0\x0d\xfe\xed',i)
        if j<0: break
        size=struct.unpack('>I',data[j+4:j+8])[0]
        out.append(data[j:j+size]); i=j+size
    return out
boot=open(sys.argv[1],'rb').read(); dtbo=open(sys.argv[2],'rb').read(); od=sys.argv[3]
for n,d in enumerate(split_dtbs(boot)): open(f'{od}/dtb{n}.dtb','wb').write(d)
# Android dtbo table: magic d7b7ab1e
magic,total,hdr,esz,cnt,off=struct.unpack('>IIIIII',dtbo[:24])
assert magic==0xd7b7ab1e, hex(magic)
for n in range(cnt):
    e=dtbo[off+n*esz:off+(n+1)*esz]; dsz,doff,ident,rev=struct.unpack('>IIII',e[:16])
    open(f'{od}/dtbo{n}.dtbo','wb').write(dtbo[doff:doff+dsz])
    print(f'dtbo{n} id=0x{ident:x} rev=0x{rev:x} size={dsz}')
