#!/usr/bin/env python3
from PIL import Image
from collections import deque
im=Image.open("aphrodite_sprites_preview.png").convert("RGBA")
# Source rectangles are taken from the supplied 768x512 sprite sheet.
specs=[
 ("player_front",(0,0,70,88),32,40),
 ("creature_green",(312,0,438,116),48,48),
 ("creature_fire",(448,0,570,116),48,48),
 ("creature_water",(578,0,768,116),48,48),
 ("grass_tile",(300,295,360,355),32,32),
 ("path_tile",(8,360,108,408),32,32),
 ("tree_sprite",(576,236,640,334),48,64),
 ("house_red",(4,408,140,512),64,64),
 ("house_blue",(144,408,288,512),64,64),
 ("house_yellow",(298,408,432,512),64,64),
]
def remove_outer_bg(img):
    px=img.load(); w,h=img.size; seen=set(); q=deque()
    for x in range(w):
        q.append((x,0)); q.append((x,h-1))
    for y in range(h):
        q.append((0,y)); q.append((w-1,y))
    while q:
        x,y=q.popleft()
        if (x,y) in seen: continue
        seen.add((x,y)); r,g,b,a=px[x,y]
        if a==0 or max(r,g,b)>38: continue
        px[x,y]=(0,0,0,0)
        for nx,ny in ((x+1,y),(x-1,y),(x,y+1),(x,y-1)):
            if 0<=nx<w and 0<=ny<h and (nx,ny) not in seen: q.append((nx,ny))
    return img
out=["#pragma once","#include <nds.h>"]
for name,box,w,h in specs:
    crop=remove_outer_bg(im.crop(box)).resize((w,h),Image.Resampling.NEAREST)
    vals=[]
    for r,g,b,a in crop.getdata():
        v=((r>>3)&31)|(((g>>3)&31)<<5)|(((b>>3)&31)<<10)
        vals.append("0x%04x"%(v|0x8000 if a>=96 else v))
    out.append("static const u16 %s[%d] = {%s};"%(name,w*h,",".join(vals)))
open("source/sprites.h","w").write("\n".join(out)+"\n")
print("Generated character, creature, terrain, tree and building sprites")
