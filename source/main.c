#include <nds.h>
#include <stdio.h>
#include <stdlib.h>
#include "sprites.h"

#define W 256
#define H 192
#define RGB(r,g,b) ((r) | ((g)<<5) | ((b)<<10))
#define C(r,g,b) RGB(r,g,b)

static u16 *fb;
static int px=120, py=142, city=0, coins=120, balls=5, outfit=0, starter=0;
static int mode=6, cursor=0, hp=60, enemy=34, wins=0, caught=0, storyPage=0, interior=0;
static const char *cities[]={"AURALIA","ROMA","PARIGI","TOKYO","IL CAIRO","LONDRA","WASHINGTON","BRASILIA","BANGKOK","ATENE","NEW YORK - LEGA"};
static const char *creatures[]={"BRILLU","IGNIX","IDROLIX"};
static const char *wild[]={"MUSCHIO","FOLGORE","RIVULO"};
static const char *storyTitle[]={"PROLOGO - IL SEGNALE","IL PROFESSORE","LE TRE CREATURE","UNA MAPPA SPEZZATA","LA PROMESSA"};
static const char *storyText[]={"Da secoli, le creature vivono\nnascoste tra le regioni.","Stanotte un'antica luce ha\nattraversato il cielo di Auralia.\nIl professor Elio ti sta cercando.","Tre compagni custodiscono\nenergie diverse. La loro origine\ne' legata a un segreto perduto.","Undici citta' sono segnate sulla\nmappa. In ognuna si nasconde\nuna traccia delle Origini.","Scegli il tuo compagno. Il viaggio\ncomincia oggi: scopri chi ha\nrisvegliato il segnale."};


static void blitSprite(int x,int y,int w,int h,const u16 *pixels){
 for(int j=0;j<h;j++) for(int i=0;i<w;i++) { u16 p=pixels[j*w+i]; if((p&0x8000) && x+i>=0 && x+i<W && y+j>=0 && y+j<H) fb[(y+j)*256+x+i]=p&0x7fff; }
}

static int absInt(int v){return v<0?-v:v;}
static int near(int x,int y,int tx,int ty){return absInt(x-tx)<25 && absInt(y-ty)<25;}
static int buildingAtPlayer(void){
 if(near(px,py,46,76)) return 0;   /* emporio */
 if(near(px,py,210,76)) return 1;  /* centro creature */
 if(near(px,py,46,174)) return 2;  /* atelier */
 if(near(px,py,210,174)) return 3; /* casa */
 return -1;
}
static int blocked(int x,int y){
 if(x<12||x>244||y<28||y>184) return 1;
 /* Solid building footprints, with a walkable approach to each entrance. */
 if(x>12&&x<76&&y>12&&y<69) return 1;
 if(x>177&&x<246&&y>9&&y<68) return 1;
 if(x>13&&x<75&&y>124&&y<181) return 1;
 if(x>178&&x<244&&y>122&&y<181) return 1;
 /* Tree trunks at the map boundary. */
 if((x<22||x>235)&&(y<76||y>140)) return 1;
 /* Fountain basin is solid; players can walk around its rim. */
 if(x>118&&x<138&&y>82&&y<108) return 1;
 return 0;
}

static void rect(int x,int y,int w,int h,u16 c){ for(int j=0;j<h;j++) for(int i=0;i<w;i++) if(x+i>=0&&x+i<W&&y+j>=0&&y+j<H) fb[(y+j)*256+x+i]=c; }
static void line(int x0,int y0,int x1,int y1,u16 c){int dx=abs(x1-x0),sx=x0<x1?1:-1,dy=-abs(y1-y0),sy=y0<y1?1:-1,err=dx+dy;for(;;){if(x0>=0&&x0<W&&y0>=0&&y0<H)fb[y0*256+x0]=c;if(x0==x1&&y0==y1)break;int e=2*err;if(e>=dy){err+=dy;x0+=sx;}if(e<=dx){err+=dx;y0+=sy;}}}
static void tree(int x,int y){
 /* Layered, rounded pixel-art canopy with a visible trunk and cast shadow. */
 rect(x+5,y+25,10,4,C(4,10,5));
 rect(x+10,y+17,5,15,C(12,10,6));
 rect(x+2,y+11,21,17,C(2,12,5));
 rect(x+5,y+5,17,18,C(3,16,6));
 rect(x+10,y+1,11,15,C(5,19,7));
 rect(x+7,y+9,5,6,C(9,24,9));
 rect(x+15,y+6,4,5,C(8,23,8));
 rect(x+3,y+17,5,5,C(4,19,7));
 rect(x+17,y+18,5,5,C(2,13,5));
 rect(x+12,y+13,3,3,C(11,26,10));
}
static void house(int x,int y,u16 roof,u16 wall){rect(x,y+17,52,34,C(7,7,6));rect(x+3,y+20,46,28,wall);rect(x-2,y+9,56,14,roof);rect(x+21,y+32,11,19,C(8,10,14));rect(x+7,y+27,10,9,C(17,24,28));rect(x+36,y+27,10,9,C(17,24,28));line(x+1,y+21,x+1,y+48,C(25,25,20));}
static void player(void){ blitSprite(px-16,py-39,32,40,player_front); if(outfit==1) rect(px-9,py-15,18,8,C(4,20,10)); if(outfit==2) rect(px-9,py-15,18,8,C(20,8,22)); }
static void ground(void){
 /* Rich layered meadow: mottled grass, tiny flowers and soft shadow patches. */
 rect(0,0,256,192,C(7,19,8));
 for(int y=0;y<192;y+=4) for(int x=0;x<256;x+=4){
  unsigned int n=(unsigned int)(x*53u+y*97u+x*y*7u+city*131u);
  if(n%3==0) rect(x+(n%3),y+(n%2),2,2,C(9,23,9));
  if(n%7==0) rect(x+1,y+2,2,1,C(5,14,7));
  if(n%29==0) rect(x+2,y,2,2,C(17,25,8));
  if(n%83==0) rect(x,y+1,1,2,C(22,27,11));
 }
 /* Hand-laid cobblestone lanes with dark joints and alternating stones. */
 rect(0,82,256,31,C(7,10,9)); rect(0,85,256,25,C(24,21,16));
 rect(113,0,30,192,C(7,10,9)); rect(116,0,24,192,C(24,21,16));
 for(int x=2;x<256;x+=12) for(int y=87;y<109;y+=8){
  int xx=x+(((y/8)&1)?5:0);
  rect(xx,y,9,5,((x+y)%3)?C(27,24,19):C(20,19,16));
  line(xx,y+4,xx+8,y+4,C(15,14,12));
 }
 for(int y=2;y<192;y+=12) for(int x=118;x<141;x+=8){
  rect(x,y,5,9,((x+y)%3)?C(27,24,19):C(20,19,16));
  line(x+4,y,x+4,y+8,C(15,14,12));
 }
 /* Branches are paved separately, with grass verges and stone edging. */
 rect(65,48,48,17,C(8,11,9));rect(68,51,44,11,C(25,22,17));
 rect(143,48,48,17,C(8,11,9));rect(144,51,44,11,C(25,22,17));
 rect(65,126,48,17,C(8,11,9));rect(68,129,44,11,C(25,22,17));
 rect(143,126,48,17,C(8,11,9));rect(144,129,44,11,C(25,22,17));
 line(0,81,255,81,C(3,12,6));line(0,113,255,113,C(3,12,6));
 line(112,0,112,191,C(3,12,6));line(143,0,143,191,C(3,12,6));
 /* Central square: patterned stone paving around a raised water garden. */
 rect(102,70,52,52,C(5,9,8));rect(106,73,44,46,C(30,27,21));
 for(int y=76;y<117;y+=8)for(int x=109;x<148;x+=10){
  rect(x,y,8,5,C(24+((x+y)%4),22+((x/10)%3),17));
  line(x,y+4,x+7,y+4,C(15,14,12));
 }
 rect(116,81,24,29,C(6,13,12));rect(119,84,18,23,C(8,22,27));
 rect(122,87,12,17,C(12,28,31));rect(126,91,4,9,C(17,30,31));
}static void flower(int x,int y,u16 colour){
 rect(x,y,2,2,colour); rect(x+3,y+2,2,2,C(24,22,10));
}
static void shrub(int x,int y){
 rect(x,y+5,12,7,C(3,14,5)); rect(x+2,y+2,8,7,C(5,21,7));
 rect(x+4,y+3,2,2,C(12,27,9));
}
static void lamp(int x,int y){
 rect(x+3,y+8,2,12,C(8,10,12)); rect(x,y+4,8,5,C(24,22,12));
 rect(x+2,y+5,4,2,C(31,29,18));
}
static void signpost(int x,int y){
 rect(x+5,y+7,2,12,C(8,10,7)); rect(x,y+2,12,7,C(18,12,5));
 rect(x+1,y+3,10,5,C(25,20,10));
}
static void npc(int x,int y,u16 coat){
 /* Small town resident, deliberately readable at DS resolution. */
 rect(x-5,y-3,10,11,C(4,5,7)); rect(x-4,y-8,8,7,C(22,16,11));
 rect(x-4,y+1,8,7,coat); rect(x-4,y+7,3,4,C(7,8,12));
 rect(x+1,y+7,3,4,C(7,8,12)); rect(x-2,y-6,2,2,C(3,5,8));
}
static void drawHouseDetail(int x,int y,u16 roof,u16 wall,int style){
 /* Original layered house facade, with roof ridge, eaves, windows and door. */
 rect(x+2,y+22,58,39,C(3,8,7));
 rect(x+5,y+25,52,32,wall);
 rect(x,y+15,62,15,roof);
 rect(x+5,y+9,52,12,roof);
 rect(x+12,y+5,38,7,roof);
 line(x+3,y+22,x+58,y+22,C(28,24,17));
 line(x+7,y+28,x+54,y+28,C(25,24,20));
 rect(x+25,y+36,13,21,C(8,10,14));
 rect(x+27,y+38,9,17,C(17,11,7));
 rect(x+9,y+33,11,12,C(7,14,20)); rect(x+10,y+34,9,10,C(13,24,29));
 line(x+14,y+34,x+14,y+44,C(25,27,25)); line(x+10,y+39,x+19,y+39,C(25,27,25));
 rect(x+43,y+33,11,12,C(7,14,20)); rect(x+44,y+34,9,10,C(13,24,29));
 line(x+48,y+34,x+48,y+44,C(25,27,25)); line(x+44,y+39,x+53,y+39,C(25,27,25));
 if(style==0){rect(x+25,y+10,13,4,C(29,24,18));rect(x+29,y+7,5,4,C(29,24,18));}
 if(style==1){rect(x+23,y+11,16,4,C(28,28,25));rect(x+26,y+8,10,3,C(28,28,25));}
 if(style==2){rect(x+20,y+10,22,4,C(27,20,10));rect(x+25,y+7,12,3,C(27,20,10));}
}
static void drawLab(int x,int y){
 /* Professor Elio's research house: larger and visually distinct. */
 rect(x+2,y+24,66,42,C(3,8,8)); rect(x+5,y+27,60,35,C(19,22,23));
 rect(x,y+17,70,15,C(8,18,25)); rect(x+5,y+10,60,12,C(10,22,29));
 rect(x+13,y+4,44,9,C(12,25,30));
 line(x+4,y+24,x+65,y+24,C(27,28,25));
 rect(x+27,y+39,16,23,C(7,10,15)); rect(x+29,y+41,12,19,C(14,24,28));
 rect(x+8,y+34,14,14,C(6,14,20)); rect(x+9,y+35,12,12,C(14,25,29));
 rect(x+48,y+34,12,14,C(6,14,20)); rect(x+49,y+35,10,12,C(14,25,29));
 rect(x+24,y+1,22,8,C(21,27,27)); rect(x+27,y-2,16,4,C(25,28,25));
 rect(x+29,y+3,12,3,C(8,23,24));
}
static void drawMarket(int x,int y){
 /* Small market kiosk with a striped awning and a readable sign. */
 rect(x+2,y+18,55,35,C(4,8,7)); rect(x+5,y+22,49,28,C(22,20,14));
 rect(x,y+12,60,12,C(10,13,16)); rect(x+3,y+14,54,8,C(25,23,18));
 for(int i=0;i<6;i++) rect(x+4+i*9,y+14,5,8,(i%2)?C(25,25,22):C(26,12,12));
 rect(x+9,y+28,42,5,C(8,13,14)); rect(x+12,y+31,36,3,C(18,24,23));
 rect(x+23,y+39,14,14,C(8,10,12));
 rect(x+16,y+5,28,7,C(7,13,16)); rect(x+18,y+6,24,5,C(26,23,16));
}
static void drawFountain(void){
 /* Decorative fountain in the square, with water highlights. */
 rect(119,83,18,24,C(7,12,11));
 rect(121,85,14,20,C(23,24,21));
 rect(123,87,10,16,C(8,21,25));
 rect(125,89,6,12,C(11,26,30));
 rect(127,91,2,2,C(29,29,28));
 rect(124,96,8,2,C(18,29,30));
 rect(117,82,22,2,C(25,25,22)); rect(117,105,22,2,C(25,25,22));
}
static void cityLandmark(void){
 /* Each destination gets a large, readable landmark in the central square. */
 switch(city){
 case 0: /* Auralia - crystal observatory */
  rect(106,62,44,8,C(7,12,18)); rect(111,55,34,10,C(13,20,25));
  rect(119,48,18,12,C(18,27,29)); rect(124,42,8,12,C(25,29,30));
  line(128,40,128,31,C(31,30,23)); rect(123,30,10,5,C(24,28,30)); break;
 case 1: /* Roma - ancient arch */
  rect(105,65,46,8,C(18,14,9)); rect(109,49,9,24,C(25,21,15));
  rect(139,49,9,24,C(25,21,15)); rect(117,48,22,8,C(28,23,16));
  rect(120,55,16,18,C(8,20,7)); line(110,47,146,47,C(29,25,18)); break;
 case 2: /* Parigi - fountain obelisk */
  rect(108,58,40,10,C(18,17,20)); rect(116,48,24,12,C(23,21,22));
  rect(123,29,10,23,C(26,24,23)); rect(125,22,6,9,C(29,26,23));
  rect(120,68,16,4,C(27,24,21)); break;
 case 3: /* Tokyo - lantern gate */
  rect(105,48,7,27,C(22,9,8)); rect(144,48,7,27,C(22,9,8));
  rect(101,43,54,7,C(27,9,8)); rect(109,36,38,6,C(29,13,9));
  rect(123,51,10,18,C(8,18,9)); rect(119,29,18,6,C(29,20,10)); break;
 case 4: /* Cairo - desert obelisk */
  rect(110,65,36,7,C(25,20,12)); rect(119,39,18,28,C(26,21,12));
  rect(123,31,10,9,C(29,25,15)); line(128,25,128,18,C(31,28,18));
  rect(116,69,24,4,C(29,23,14)); break;
 case 5: /* London - clock tower */
  rect(116,42,24,31,C(22,21,17)); rect(121,31,14,13,C(25,23,18));
  rect(124,22,8,10,C(27,24,18)); rect(122,50,12,12,C(8,14,18));
  line(128,55,128,49,C(31,28,18)); line(128,55,133,57,C(31,28,18)); break;
 case 6: /* Washington - civic monument */
  rect(115,37,26,36,C(24,23,20)); rect(119,28,18,10,C(27,26,23));
  rect(123,20,10,9,C(29,28,25)); rect(111,69,34,5,C(28,26,22)); break;
 case 7: /* Brasilia - twin modern towers */
  rect(110,39,12,33,C(17,24,25)); rect(134,39,12,33,C(17,24,25));
  rect(107,35,18,5,C(23,27,25)); rect(131,35,18,5,C(23,27,25));
  line(116,41,116,69,C(29,29,25)); line(140,41,140,69,C(29,29,25));
  rect(121,59,14,5,C(26,21,14)); break;
 case 8: /* Bangkok - temple roof */
  rect(108,55,40,18,C(22,18,12)); rect(104,48,48,8,C(26,17,9));
  rect(111,41,34,7,C(28,20,9)); rect(117,35,22,6,C(30,23,12));
  rect(124,24,8,12,C(29,25,15)); break;
 case 9: /* Athens - classical columns */
  rect(106,43,44,7,C(27,25,20)); rect(111,50,6,22,C(27,26,21));
  rect(121,50,6,22,C(27,26,21)); rect(131,50,6,22,C(27,26,21));
  rect(141,50,6,22,C(27,26,21)); rect(108,72,40,5,C(24,22,18)); break;
 default: /* New York - skyline */
  rect(105,43,12,30,C(15,20,25)); rect(119,30,15,43,C(18,23,27));
  rect(137,38,13,35,C(13,19,24)); rect(123,22,7,9,C(26,25,21));
  for(int y=36;y<68;y+=7){rect(122,y,2,2,C(29,27,16));rect(128,y,2,2,C(29,27,16));}
  break;
 }
}
static void drawTown(void){
 ground();
 /* Broad garden beds and ornamental stone borders give each block a distinct edge. */
 for(int x=5;x<105;x+=18){rect(x,31,11,2,C(17,24,10));rect(x,154,11,2,C(17,24,10));}
 for(int y=20;y<170;y+=18){rect(7,y,2,10,C(16,23,9));rect(247,y,2,10,C(16,23,9));}
 /* Perimeter trees and curved garden clusters frame the neighbourhood. */
 tree(0,0); tree(28,0); tree(57,0); tree(86,0); tree(171,0); tree(200,0); tree(229,0);
 tree(0,145); tree(29,146); tree(58,145); tree(171,145); tree(200,145); tree(229,145);
 tree(0,48); tree(0,112); tree(229,48); tree(229,112);
 /* Four architectural silhouettes: clinic, observatory, market and residence. */
 drawHouseDetail(13,13,C(25,10,8),C(27,24,19),0);
 drawLab(178,10);
 drawMarket(14,124);
 drawHouseDetail(179,122,C(9,15,25),C(27,23,17),2);
 /* Roof highlights, stone foundations, flower boxes and illuminated windows. */
 line(17,28,68,28,C(31,20,14));line(182,137,234,137,C(22,24,31));
 rect(21,62,46,3,C(11,12,10));rect(186,171,45,3,C(11,12,10));
 for(int x=20;x<68;x+=8){rect(x,55,4,2,C(29,18,11));rect(x+1,58,2,2,C(18,12,8));}
 for(int x=185;x<234;x+=8){rect(x,164,4,2,C(16,20,27));rect(x+1,167,2,2,C(10,14,20));}
 /* Garden borders, fences, hedges and flower beds. */
 for(int x=79;x<108;x+=7){shrub(x,28);shrub(x,147);}
 for(int x=148;x<178;x+=7){shrub(x,28);shrub(x,147);}
 line(80,43,105,43,C(3,12,5)); line(150,43,175,43,C(3,12,5));
 line(80,157,105,157,C(3,12,5)); line(150,157,175,157,C(3,12,5));
 flower(83,68,C(29,12,14)); flower(94,66,C(27,25,8)); flower(101,70,C(12,18,30));
 flower(154,66,C(12,18,30)); flower(164,68,C(29,12,14)); flower(173,70,C(27,25,8));
 flower(83,119,C(29,12,14)); flower(96,123,C(27,25,8)); flower(165,120,C(12,18,30));
 /* Benches, lanterns, notice board and a path-side sign. */
 lamp(91,74); lamp(160,115); lamp(215,87); lamp(39,87);
 rect(77,94,17,3,C(7,10,8)); rect(79,97,13,2,C(18,14,10));
 rect(165,94,17,3,C(7,10,8)); rect(167,97,13,2,C(18,14,10));
 signpost(151,133);
 drawFountain();
 cityLandmark();
 /* Residents occupy different parts of the square. */
 npc(91,99,C(8,17,25)); npc(166,99,C(23,12,5)); npc(73,61,C(12,19,9));
 /* A city identity accent changes by destination. */
 if(city==1){rect(119,77,18,3,C(26,18,10));flower(126,111,C(29,20,9));}
 else if(city==2){flower(117,76,C(24,12,28));flower(137,76,C(24,12,28));}
 else if(city==3){flower(117,118,C(31,20,25));flower(137,118,C(31,20,25));}
 else if(city==4){rect(119,88,18,3,C(8,18,23));}
 else if(city==5){lamp(72,75);lamp(184,115);}
 else if(city==6){shrub(118,68);shrub(135,68);}
 else if(city==7){flower(117,119,C(30,18,5));flower(137,119,C(10,20,29));}
 else if(city==8){rect(119,84,18,2,C(29,23,9));}
 else if(city==9){line(117,80,139,80,C(26,26,22));line(117,113,139,113,C(26,26,22));}
 else if(city==10){line(127,84,127,110,C(25,24,17));}
 player();
 rect(5,5,246,15,C(2,5,8));
}
static void drawInterior(void){
 rect(0,0,256,192,C(5,8,11)); rect(8,8,240,176,C(22,20,16));
 rect(14,14,228,164,C(17,18,17));
 for(int y=18;y<178;y+=16) for(int x=18;x<238;x+=16){rect(x,y,14,14,((x/16+y/16)&1)?C(19,19,17):C(21,20,17));line(x,y+14,x+14,y+14,C(12,13,12));}
 rect(8,8,240,12,C(8,13,18)); rect(8,8,12,176,C(8,13,18)); rect(236,8,12,176,C(8,13,18)); rect(8,172,240,12,C(8,13,18));
 if(interior==0){rect(34,36,188,30,C(9,12,13));rect(38,40,180,22,C(23,18,12));rect(45,76,166,35,C(12,10,8));rect(50,80,156,27,C(25,20,13));for(int i=0;i<5;i++){rect(58+i*29,84,20,17,C(7+i,15,12));rect(61+i*29,87,14,11,C(20,18,10));}}
 else if(interior==1){rect(28,30,200,30,C(8,15,18));rect(34,36,188,18,C(15,25,26));rect(42,78,172,52,C(8,13,16));rect(48,84,160,40,C(19,25,25));for(int i=0;i<3;i++){rect(62+i*48,91,32,25,C(8,17,19));rect(67+i*48,96,22,15,C(13,25,26));}}
 else if(interior==2){rect(26,35,204,22,C(8,12,17));rect(32,41,192,10,C(18,23,26));rect(35,78,80,48,C(8,12,12));rect(41,84,68,36,C(23,20,17));rect(139,78,80,48,C(8,12,12));rect(145,84,68,36,C(23,20,17));}
 else {rect(42,35,172,42,C(8,12,16));rect(48,41,160,30,C(20,22,23));rect(35,111,78,42,C(8,10,12));rect(41,117,66,30,C(23,17,13));rect(143,111,78,42,C(8,10,12));rect(149,117,66,30,C(23,17,13));}
 rect(113,158,30,18,C(8,10,14));rect(118,162,20,14,C(16,12,9));blitSprite(px-16,py-39,32,40,player_front);
}
static void drawBattle(void){rect(0,0,256,192,C(13,20,28));rect(0,102,256,90,C(5,17,8));rect(0,92,256,12,C(9,25,12));rect(20,35,75,5,C(2,3,4));rect(20,40,75,22,C(22,24,18));rect(25,45,65,5,C(9,20,10));rect(161,110,75,5,C(2,3,4));rect(161,115,75,22,C(22,24,18));rect(166,120,65,5,C(9,20,10));}
static void drawCreature(int x,int y,int kind){const u16 *s=kind==0?creature_green:(kind==1?creature_fire:creature_water);blitSprite(x-24,y-24,48,48,s);}
static void render(void){if(mode==3){drawBattle();drawCreature(190,72,(wins+caught)%3);drawCreature(65,145,starter);}else if(mode==10)drawInterior();else drawTown();}

int main(void){
 videoSetMode(MODE_FB0); vramSetBankA(VRAM_A_LCD); videoSetModeSub(MODE_0_2D); vramSetBankC(VRAM_C_SUB_BG); fb=(u16*)VRAM_A; consoleInit(NULL,0,BgType_Text4bpp,BgSize_T_256x256,31,0,false,true);
 int redraw=1;
 while(1){
  scanKeys();u16 k=keysDownRepeat();
  /* Touch controls belong to the lower DS screen. A tap selects and confirms. */
  if(keysDown() & KEY_TOUCH){
   touchPosition touch; touchRead(&touch);
   int row=touch.py/8;
   if(mode==1){
    if(touch.py<58) k|=KEY_X;
    else if(touch.py<96) k|=KEY_START;
    else if(touch.py<132) k|=KEY_Y;
    else k|=KEY_A;
   }else if(mode==0){
    cursor=touch.py<112?0:(touch.py<152?1:2); k|=KEY_A;
   }else if(mode==2){
    cursor=row-5; if(cursor<0)cursor=0;if(cursor>10)cursor=10;k|=KEY_A;
   }else if(mode==4||mode==5||mode==3){
    cursor=(touch.py/8-(mode==3?15:8));
    if(cursor<0)cursor=0;if(cursor>(mode==3?2:2))cursor=mode==3?2:2;k|=KEY_A;
   }else if(mode==7){
    cursor=(touch.py/8)-6;if(cursor<0)cursor=0;if(cursor>3)cursor=3;k|=KEY_A;
   }else if(mode==8||mode==9||mode==6){k|=KEY_A;}
  }
  if(k) redraw=1;
  if(mode==6){if(k&(KEY_A|KEY_START)){storyPage++;if(storyPage>=5){mode=0;cursor=0;}}if(k&KEY_B){mode=0;cursor=0;}}
  else if(mode==0){if(k&KEY_UP)cursor=(cursor+2)%3;if(k&KEY_DOWN)cursor=(cursor+1)%3;if(k&KEY_A){starter=cursor;mode=1;}}
  else if(mode==1){
   if(k&KEY_START){mode=7;cursor=0;} if(k&KEY_Y){mode=8;}
   int nx=px,ny=py; if(k&KEY_UP)ny-=3;if(k&KEY_DOWN)ny+=3;if(k&KEY_LEFT)nx-=3;if(k&KEY_RIGHT)nx+=3; if(!blocked(nx,ny)){px=nx;py=ny;}
   if(k&KEY_X){mode=2;cursor=0;}
   if(k&KEY_A){int b=buildingAtPlayer();if(b>=0){interior=b;mode=10;cursor=0;}else if(py>=80&&py<=115){mode=3;enemy=34;cursor=0;}}
  }else if(mode==2){if(k&KEY_UP)cursor=(cursor+10)%11;if(k&KEY_DOWN)cursor=(cursor+1)%11;if(k&KEY_A){city=cursor;mode=1;px=120;py=142;}if(k&KEY_B)mode=1;}
  else if(mode==4){if(k&KEY_UP)cursor=(cursor+2)%3;if(k&KEY_DOWN)cursor=(cursor+1)%3;if(k&KEY_A){if(cursor==0&&coins>=80){coins-=80;balls+=5;}else if(cursor==1&&coins>=30){coins-=30;hp=60;}else mode=1;}if(k&KEY_B)mode=1;}
  else if(mode==5){if(k&KEY_UP)cursor=(cursor+2)%3;if(k&KEY_DOWN)cursor=(cursor+1)%3;if(k&KEY_A){int cost[3]={0,40,60};if(cursor==outfit||coins>=cost[cursor]){if(cursor!=outfit)coins-=cost[cursor];outfit=cursor;}}if(k&KEY_B)mode=1;}
  else if(mode==7){if(k&KEY_UP)cursor=(cursor+3)%4;if(k&KEY_DOWN)cursor=(cursor+1)%4;if(k&KEY_A){if(cursor==0)mode=1;else if(cursor==1)mode=8;else if(cursor==2){hp=60;mode=1;}else{mode=6;storyPage=0;}}if(k&KEY_B)mode=1;}
  else if(mode==8){if(k&KEY_B||k&KEY_A)mode=1;}
  else if(mode==9){if(k&KEY_A||k&KEY_B)mode=1;}
  else if(mode==10){if(k&KEY_B){mode=1;px=120;py=142;}if(k&KEY_A){if(interior==0){mode=4;cursor=0;}else if(interior==1){mode=9;cursor=0;}else if(interior==2){mode=5;cursor=outfit;}else{hp=60;mode=1;px=120;py=142;}}}
  else if(mode==3){if(k&KEY_UP)cursor=(cursor+2)%3;if(k&KEY_DOWN)cursor=(cursor+1)%3;if(k&KEY_A){if(cursor==0){enemy-=16;hp-=6;if(enemy<=0){wins++;coins+=25;mode=1;}}else if(cursor==1&&balls>0){balls--;if(enemy<=22){caught++;mode=1;}else hp-=5;}else mode=1;if(hp<=0){hp=60;mode=1;}}if(k&KEY_B)mode=1;}
  if(redraw){
  render();consoleClear();
  if(mode==0){printf("\x1b[2;5HAPHRODITE");printf("\x1b[5;3HIL SEGRETO DELLE ORIGINI");printf("\x1b[10;3HScegli il compagno:");for(int i=0;i<3;i++)printf("\x1b[%d;4H%s %s",13+i*2,cursor==i?">":" ",creatures[i]);printf("\x1b[21;2HA conferma");}
  else if(mode==1){printf("\x1b[1;2H%s  MONETE:%d  SFERE:%d",cities[city],coins,balls);printf("\x1b[4;2H%s  HP:%d/60  ABITO:%d",creatures[starter],hp,outfit+1);printf("\x1b[7;2HA vicino a una porta: interagisci");printf("\x1b[10;2HX: viaggio tra le citta'");printf("\x1b[13;2HSTART: pausa   Y: diario");printf("\x1b[18;2HVittorie:%d  Catture:%d",wins,caught);}
  else if(mode==2){printf("\x1b[2;4HVIAGGIO - SCEGLI CITTA'");for(int i=0;i<11;i++)printf("\x1b[%d;2H%s %s",5+i,cursor==i?">":" ",cities[i]);printf("\x1b[22;2HA viaggia  B indietro");}
  else if(mode==4){printf("\x1b[3;4HEMPORIO DELLE SFERE");printf("\x1b[8;2H%s 5 sfere - 80 monete",cursor==0?">":" ");printf("\x1b[11;2H%s Cura - 30 monete",cursor==1?">":" ");printf("\x1b[14;2H%s Esci",cursor==2?">":" ");printf("\x1b[19;2HMonete:%d  Sfere:%d",coins,balls);}
  else if(mode==5){printf("\x1b[3;4HATELIER AURORA");for(int i=0;i<3;i++)printf("\x1b[%d;2H%s Abito %d",8+i*3,cursor==i?">":" ",i+1);printf("\x1b[19;2HMonete:%d",coins);}
  else if(mode==9){printf("\x1b[3;4HCENTRO AURALIA");printf("\x1b[7;2HLa tua squadra e in salute.");printf("\x1b[10;2HLe creature ti aspettano!");printf("\x1b[15;2HA o B per uscire");}
  else if(mode==10){const char *rooms[]={"EMPORIO - INTERNO","CENTRO CREATURE - INTERNO","ATELIER - INTERNO","CASA - INTERNO"};printf("\x1b[2;4H%s",rooms[interior]);printf("\x1b[7;2HSei entrato nell'edificio.");printf("\x1b[11;2HA: interagisci con il banco");printf("\x1b[15;2HB: esci dall'edificio");}
  else if(mode==7){printf("\x1b[2;5HPAUSA - APHRODITE");printf("\x1b[6;3H%s Continua",cursor==0?">":" ");printf("\x1b[9;3H%s Diario e squadra",cursor==1?">":" ");printf("\x1b[12;3H%s Ripristina HP",cursor==2?">":" ");printf("\x1b[15;3H%s Torna al prologo",cursor==3?">":" ");printf("\x1b[21;2HA conferma  B indietro");}
  else if(mode==8){printf("\x1b[2;5HDIARIO DI VIAGGIO");printf("\x1b[5;2HCitta: %s",cities[city]);printf("\x1b[8;2HCompagno: %s",creatures[starter]);printf("\x1b[11;2HVittorie: %d  Catture: %d",wins,caught);printf("\x1b[14;2HMonete: %d  Sfere: %d",coins,balls);printf("\x1b[17;2HHP: %d/60  Abito: %d",hp,outfit+1);printf("\x1b[21;2HA/B indietro");}
  else if(mode==6){printf("\x1b[2;3H%s",storyTitle[storyPage]);printf("\x1b[6;2H%s",storyText[storyPage]);printf("\x1b[19;2HPagina %d/5",storyPage+1);printf("\x1b[22;2HA continua  B salta");}
  else if(mode==3){printf("\x1b[2;4HINCONTRO SELVATICO");printf("\x1b[5;2H%s  HP:%d",wild[(wins+caught)%3],enemy);printf("\x1b[10;2H%s  HP:%d",creatures[starter],hp);printf("\x1b[16;2H%s Attacca",cursor==0?">":" ");printf("\x1b[18;2H%s Usa sfera (%d)",cursor==1?">":" ",balls);printf("\x1b[20;2H%s Fuggi",cursor==2?">":" ");}
  else {printf("\x1b[2;4HAPHRODITE");printf("\x1b[6;2HMenu non disponibile");printf("\x1b[22;2HA/B indietro");}
  redraw=0;
  }
  swiWaitForVBlank();
 }
 return 0;
}
