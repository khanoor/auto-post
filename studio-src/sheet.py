# contact sheet of every fNNN.png in a folder (stdlib only): python3 sheet.py out2
import zlib,struct,glob,sys,re
d=sys.argv[1]
def rd(fn):
    b=open(fn,'rb').read(); i=8; idat=b''
    while i<len(b):
        n=struct.unpack('>I',b[i:i+4])[0]; t=b[i+4:i+8]; x=b[i+8:i+8+n]
        if t==b'IHDR': w,h=struct.unpack('>II',x[:8])
        if t==b'IDAT': idat+=x
        i+=12+n
    raw=zlib.decompress(idat); return w,h,[raw[y*(w*3+1)+1:(y+1)*(w*3+1)] for y in range(h)]
fs=sorted(glob.glob(d+'/f[0-9]*.png'),key=lambda s:int(re.findall(r'\d+',s.split('/')[-1])[0]))
ims=[rd(f) for f in fs]; w,h=ims[0][0]//2,ims[0][1]//2; cols=5; rows=(len(ims)+cols-1)//cols
out=[]
for r in range(rows):
    for y in range(h):
        line=b''
        for c in range(cols):
            k=r*cols+c
            line+= b''.join(ims[k][2][y*2][x*6:x*6+3] for x in range(w)) if k<len(ims) else b'\0'*w*3
        out.append(b'\0'+line)
def chunk(t,x): return struct.pack('>I',len(x))+t+x+struct.pack('>I',zlib.crc32(t+x))
open(d+'/sheet.png','wb').write(b'\x89PNG\r\n\x1a\n'+chunk(b'IHDR',struct.pack('>IIBBBBB',w*cols,h*rows,8,2,0,0,0))+chunk(b'IDAT',zlib.compress(b''.join(out),3))+chunk(b'IEND',b''))
print(fs)
