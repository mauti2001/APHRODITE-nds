#!/usr/bin/env python3
# APHRODITE - original pixel-art sprite generator.
# Draws a new coherent set of sprites without relying on the old preview sheet.
from PIL import Image, ImageDraw

TRANSPARENT=(0,0,0,0)
def canvas(w,h):
    return Image.new("RGBA",(w,h),TRANSPARENT)
def save_array(out,name,im):
    im=im.convert("RGBA")
    vals=[]
    for r,g,b,a in im.getdata():
        v=((r>>3)&31)|(((g>>3)&31)<<5)|(((b>>3)&31)<<10)
        vals.append("0x%04x"%(v|0x8000 if a>=96 else v))
    out.append("static const u16 %s[%d] = {%s};"%(name,im.width*im.height,",".join(vals)))

def hero():
    im=canvas(32,40); d=ImageDraw.Draw(im)
    # shadow, boots, trousers, jacket, backpack, face, hair and cap
    d.ellipse((5,35,27,39),fill=(18,25,30,150))
    d.rectangle((8,27,14,35),fill=(35,48,77)); d.rectangle((18,27,24,35),fill=(35,48,77))
    d.rectangle((7,34,15,37),fill=(32,25,24)); d.rectangle((17,34,25,37),fill=(32,25,24))
    d.rectangle((6,16,10,27),fill=(125,72,37)); d.rectangle((22,16,26,27),fill=(125,72,37))
    d.rectangle((9,17,23,29),fill=(30,103,116)); d.rectangle((12,20,20,29),fill=(42,139,145))
    d.rectangle((11,8,21,19),fill=(226,166,119)); d.rectangle((9,7,23,12),fill=(48,35,29))
    d.rectangle((10,4,22,9),fill=(38,72,92)); d.rectangle((8,8,24,11),fill=(38,72,92))
    d.rectangle((13,13,14,14),fill=(30,34,39)); d.rectangle((19,13,20,14),fill=(30,34,39))
    d.rectangle((15,16,18,17),fill=(145,76,61))
    d.rectangle((10,18,13,21),fill=(236,193,142)); d.rectangle((19,18,22,21),fill=(236,193,142))
    d.point((15,23),fill=(230,190,135)); d.point((16,24),fill=(230,190,135))
    return im

def creature(kind):
    im=canvas(48,48); d=ImageDraw.Draw(im)
    d.ellipse((5,39,43,46),fill=(16,25,27,150))
    if kind=="green":
        dark=(28,91,55); mid=(62,166,91); light=(135,218,119)
        d.ellipse((8,15,40,42),fill=dark); d.ellipse((11,11,37,39),fill=mid)
        d.polygon([(23,14),(15,2),(27,9),(33,0),(34,16)],fill=(50,137,70))
        d.ellipse((15,21,21,28),fill=(245,244,208)); d.ellipse((28,21,34,28),fill=(245,244,208))
        d.point((19,24),fill=(24,38,31)); d.point((31,24),fill=(24,38,31))
        d.arc((19,27,31,36),0,180,fill=(24,65,43),width=2)
        d.ellipse((4,26,14,35),fill=light); d.ellipse((34,26,44,35),fill=light)
    elif kind=="fire":
        d.polygon([(8,39),(5,26),(12,17),(14,5),(23,14),(29,2),(34,17),(43,25),(40,40)],fill=(174,55,34))
        d.ellipse((9,16,39,43),fill=(229,91,39)); d.ellipse((14,20,34,40),fill=(250,151,53))
        d.polygon([(17,27),(22,18),(27,27),(33,21),(32,34),(17,35)],fill=(255,203,91))
        d.ellipse((15,23,21,29),fill=(255,241,190)); d.ellipse((28,23,34,29),fill=(255,241,190))
        d.point((19,26),fill=(50,38,35)); d.point((31,26),fill=(50,38,35))
    else:
        d.ellipse((7,15,41,43),fill=(42,100,163)); d.ellipse((11,10,37,39),fill=(75,157,211))
        d.polygon([(12,17),(17,4),(22,15),(30,3),(36,18)],fill=(100,190,225))
        d.ellipse((15,22,21,29),fill=(240,250,255)); d.ellipse((28,22,34,29),fill=(240,250,255))
        d.point((19,25),fill=(22,43,64)); d.point((32,25),fill=(22,43,64))
        d.arc((18,28,31,36),0,180,fill=(25,73,112),width=2)
        d.ellipse((3,29,12,37),fill=(130,210,232)); d.ellipse((36,29,45,37),fill=(130,210,232))
    return im

def grass():
    im=canvas(32,32); d=ImageDraw.Draw(im)
    d.rectangle((0,0,31,31),fill=(72,143,69))
    for x,y,c in [(3,4,(91,164,76)),(12,7,(55,126,61)),(23,3,(105,174,79)),(7,18,(54,126,60)),(18,15,(91,162,72)),(27,24,(53,120,58)),(5,27,(105,174,79)),(20,28,(83,151,67))]:
        d.rectangle((x,y,x+2,y+2),fill=c)
    return im
def path():
    im=canvas(32,32); d=ImageDraw.Draw(im)
    d.rectangle((0,0,31,31),fill=(174,151,111))
    for y in (0,10,21,31): d.line((0,y,31,y),fill=(119,101,77),width=1)
    for x in (7,20): d.line((x,0,x,10),fill=(133,113,84)); d.line((x-8,11,x-8,21),fill=(133,113,84)); d.line((x,22,x,31),fill=(133,113,84))
    for x,y in [(3,4),(14,14),(25,26),(27,6)]: d.point((x,y),fill=(207,185,143))
    return im
def tree():
    im=canvas(48,64); d=ImageDraw.Draw(im)
    d.ellipse((5,55,43,62),fill=(20,38,25,150)); d.rectangle((20,39,28,59),fill=(105,69,39))
    d.ellipse((5,17,42,49),fill=(27,91,48)); d.ellipse((9,8,39,42),fill=(42,128,60))
    d.ellipse((16,2,34,29),fill=(66,157,72)); d.rectangle((13,22,20,29),fill=(92,181,82))
    d.rectangle((29,15,35,22),fill=(87,177,80)); d.rectangle((9,32,16,39),fill=(49,143,64))
    return im
def house(roof,wall,trim):
    im=canvas(64,64); d=ImageDraw.Draw(im)
    d.ellipse((3,57,61,63),fill=(20,29,28,130))
    d.rectangle((7,23,57,57),fill=(68,57,49)); d.rectangle((10,26,54,55),fill=wall)
    d.polygon([(3,25),(32,4),(61,25),(56,30),(32,12),(8,30)],fill=roof)
    d.line((5,25,32,5,59,25),fill=trim,width=3)
    d.rectangle((26,38,38,57),fill=(66,43,35)); d.rectangle((28,40,36,56),fill=(111,76,49))
    for x in (13,43):
        d.rectangle((x,33,x+9,43),fill=(34,71,91)); d.rectangle((x-1,32,x+10,44),outline=trim,width=2)
        d.line((x+4,33,x+4,43),fill=trim); d.line((x,38,x+9,38),fill=trim)
    d.rectangle((7,53,57,57),fill=trim)
    return im

out=["#pragma once","#include <nds.h>"]
save_array(out,"player_front",hero())
save_array(out,"creature_green",creature("green"))
save_array(out,"creature_fire",creature("fire"))
save_array(out,"creature_water",creature("water"))
save_array(out,"grass_tile",grass())
save_array(out,"path_tile",path())
save_array(out,"tree_sprite",tree())
save_array(out,"house_red",house((151,55,47),(207,158,112),(239,198,139)))
save_array(out,"house_blue",house((48,91,139),(151,185,192),(202,220,208)))
save_array(out,"house_yellow",house((174,126,49),(216,190,126),(247,222,158)))
open("source/sprites.h","w").write("\n".join(out)+"\n")
print("Generated the redesigned APHRODITE pixel-art sprite set")
