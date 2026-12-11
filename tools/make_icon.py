#!/usr/bin/env python3
import struct, zlib
W=H=512
pixels=bytearray()
def inside_poly(x,y,pts):
    c=False
    j=len(pts)-1
    for i in range(len(pts)):
        xi,yi=pts[i]; xj,yj=pts[j]
        if ((yi>y)!=(yj>y)) and x < (xj-xi)*(y-yi)/(yj-yi+1e-9)+xi: c=not c
        j=i
    return c
for y in range(H):
    pixels.append(0)
    for x in range(W):
        col=(12,20,32)
        if 0<=y<12: col=(25,190,220)
        if inside_poly(x,y,[(0,390),(512,310),(512,512),(0,512)]): col=(29,39,53)
        if inside_poly(x,y,[(105,280),(295,280),(330,315),(390,315),(420,370),(420,405),(90,405),(90,340)]): col=(38,178,205)
        if inside_poly(x,y,[(120,292),(278,292),(300,318),(120,318)]): col=(180,220,230)
        if ((x-160)**2+(y-405)**2<29**2) or ((x-355)**2+(y-405)**2<29**2): col=(8,12,18)
        if ((x-160)**2+(y-405)**2<13**2) or ((x-355)**2+(y-405)**2<13**2): col=(190,205,215)
        if 45<x<467 and 438<y<444: col=(32,190,220)
        pixels.extend(col)
def chunk(t,d): return struct.pack("!I",len(d))+t+d+struct.pack("!I",zlib.crc32(t+d)&0xffffffff)
raw=bytes(pixels)
png=b"\x89PNG\r\n\x1a\n"+chunk(b"IHDR",struct.pack("!2I5B",W,H,8,2,0,0,0))+chunk(b"IDAT",zlib.compress(raw,9))+chunk(b"IEND",b"")
open("icon0.png","wb").write(png)
