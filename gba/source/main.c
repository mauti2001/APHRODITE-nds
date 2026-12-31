#include <gba.h>
#include "world.h"
#include "sprites.h"
#include <stdint.h>
#include <stdbool.h>
#define W 240
#define H 160
#define VRAM ((volatile uint16_t*)0x06000000)
#define RGB(r,g,b) ((uint16_t)(((r)&31)|(((g)&31)<<5)|(((b)&31)<<10)))
#define KA (1u<<0)
#define KB (1u<<1)
#define KR (1u<<4)
#define KL (1u<<5)
#define KU (1u<<6)
#define KD (1u<<7)
#define KS (1u<<3)
static uint16_t keys,oldKeys;
static int px=116,py=78,fx=98,fy=90,steps=0,hp=20,wildHp=14,mode=0,messageTimer=0;
static bool questDone=false;
static bool mapMode=false;
static uint8_t currentRegion=0, selectedRegion=0;
static const int mapX[9]={83,104,181,127,63,45,91,197,143};
static const int mapY[9]={55,39,58,102,72,48,119,112,83};
static const uint16_t grass=RGB(10,22,10),path=RGB(24,18,9),water=RGB(7,17,27),tree=RGB(4,13,6),trunk=RGB(18,10,5),wall=RGB(25,18,13),roof=RGB(25,7,8),skin=RGB(29,20,13),blue=RGB(6,14,29),gold=RGB(31,25,8),white=RGB(31,31,31),black=RGB(1,2,4),green=RGB(8,27,13);
static inline void p(int x,int y,uint16_t c){if(x>=0&&x<W&&y>=0&&y<H)VRAM[y*W+x]=c;}
static void r(int x,int y,int w,int h,uint16_t c){for(int yy=y;yy<y+h;yy++)for(int xx=x;xx<x+w;xx++)p(xx,yy,c);}
static void b(int x,int y,int w,int h,uint16_t c){r(x,y,w,1,c);r(x,y+h-1,w,1,c);r(x,y,1,h,c);r(x+w-1,y,1,h,c);}
static void clear(uint16_t c){for(int i=0;i<W*H;i++)VRAM[i]=c;}
static void disk(int x,int y,int rad,uint16_t c){for(int yy=-rad;yy<=rad;yy++)for(int xx=-rad;xx<=rad;xx++)if(xx*xx+yy*yy<=rad*rad)p(x+xx,y+yy,c);}
static const uint16_t glyphs[37]={0x5F,0x7C,0x39,0x7A,0x4F,0x47,0x3D,0x57,0x29,0x38,0x57,0x38,0x55,0x55,0x3D,0x4F,0x6D,0x4F,0x3E,0x49,0x3D,0x35,0x3D,0x55,0x15,0x6A,0x3F,0x06,0x5B,0x4F,0x66,0x6D,0x7D,0x07,0x7F,0x6F,0x40};
static void txt(int x,int y,const char*s,uint16_t c){for(;*s;s++,x+=4){int i=-1;if(*s>='A'&&*s<='Z')i=*s-'A';else if(*s>='0'&&*s<='9')i=26+*s-'0';else if(*s=='-')i=36;if(i<0)continue;for(int yy=0;yy<5;yy++)for(int xx=0;xx<3;xx++)if(glyphs[i]&(1<<(yy*3+xx)))p(x+xx,y+yy,c);}}
static void ground(void){uint16_t biome=grass;if(currentRegion==3)biome=RGB(24,18,8);else if(currentRegion==2||currentRegion==8)biome=RGB(12,17,12);else if(currentRegion==6||currentRegion==7)biome=RGB(5,22,13);else if(currentRegion==4)biome=RGB(12,17,18);clear(biome);for(int y=0;y<H;y+=16)for(int x=0;x<W;x+=16)if((x*13+y*7)%11==0)p(x+(x+y)%13,y+(x*3)%13,RGB(8,18,8));r(0,132,240,12,water);for(int x=20;x<80;x+=18)r(x,130,9,16,path);r(87,0,26,160,path);r(91,0,2,160,RGB(28,22,12));for(int y=22;y<55;y+=8)for(int x=150;x<220;x+=9){r(x,y,4,5,green);p(x+2,y-1,RGB(14,29,12));}r(20,35,48,31,wall);r(16,30,56,12,roof);r(21,27,46,5,RGB(29,10,9));r(38,49,12,17,RGB(10,9,9));r(25,42,8,8,blue);r(55,42,8,8,blue);r(76,75,3,12,trunk);r(70,68,15,8,trunk);r(68,62,19,10,tree);for(int y=18;y<112;y+=25){disk(18,y,9,tree);r(16,y,4,13,trunk);disk(224,y+7,10,tree);r(222,y+7,4,12,trunk);}}
static void drawSprite(int x,int y,const uint16_t *data,int w,int h){for(int yy=0;yy<h;yy++)for(int xx=0;xx<w;xx++){uint16_t c=data[yy*w+xx];if(c!=SPRITE_TRANSPARENT)p(x+xx,y+yy,c);}}
static void hero(int x,int y){for(int i=0;i<384;i++){unsigned char ch=(unsigned char)player_sprite4[i>>1];unsigned char v=(i&1)?(ch&15):(ch>>4);if(v<15)p(x-2+(i%16),y-4+(i/16),player_palette[v]);}}
static void brillu(int x,int y){disk(x+7,y+10,6,RGB(9,24,10));disk(x+7,y+9,4,RGB(19,30,12));disk(x+3,y+6,3,RGB(22,29,13));disk(x+3,y+5,2,RGB(29,25,10));r(x+1,y+12,3,3,RGB(8,17,8));r(x+9,y+13,3,3,RGB(8,17,8));r(x+1,y+1,2,5,RGB(9,25,12));r(x+4,y,2,5,RGB(12,29,15));p(x+4,y+5,black);p(x+6,y+5,black);disk(x+12,y+10,2,RGB(17,24,9));}
static void overworld(void){ground();r(75,91,3,10,trunk);r(69,88,16,7,gold);b(69,88,16,7,trunk);brillu(fx,fy);hero(px,py);r(3,3,105,14,black);b(3,3,105,14,gold);txt(8,8,"AURALIA",white);r(148,3,89,14,black);b(148,3,89,14,gold);txt(153,8,"BRILLU WITH YOU",white);r(3,145,234,12,black);b(3,145,234,12,gold);txt(8,149,questDone?"QUEST COMPLETE":"A FIND THE LOST SEED",white);if(messageTimer>0){r(8,112,224,27,black);b(8,112,224,27,white);txt(14,118,"TALK TO THE ELDER",gold);txt(14,127,"PRESS A NEAR HOUSE",white);}}
static void worldMap(void){
 clear(RGB(5,12,22));
 /* stylized Auralia landmass */
 disk(62,64,35,RGB(12,23,17));disk(98,49,31,RGB(12,23,17));
 disk(145,52,36,RGB(12,23,17));disk(183,76,28,RGB(12,23,17));
 disk(111,94,34,RGB(12,23,17));disk(73,112,22,RGB(12,23,17));
 disk(168,117,25,RGB(12,23,17));
 /* sea channels and route links */
 for(int i=0;i<8;i++){int x1=mapX[i],y1=mapY[i],x2=mapX[i+1],y2=mapY[i+1];int n=24;for(int k=0;k<n;k++){int x=x1+(x2-x1)*k/n,y=y1+(y2-y1)*k/n;if((k%3)==0)p(x,y,RGB(19,22,8));}}
 r(3,3,234,17,black);b(3,3,234,17,gold);txt(9,9,"AURALIA WORLD MAP",white);
 for(int i=0;i<9;i++){uint16_t col=(i==selectedRegion)?gold:RGB(15,24,16);disk(mapX[i],mapY[i],(i==selectedRegion)?6:4,col);if(i==selectedRegion)disk(mapX[i],mapY[i],2,white);}
 txt(7,139,"D PAD SELECT A TRAVEL",white);
 r(5,119,230,15,black);b(5,119,230,15,gold);
 /* region label uses short capital names */
 switch(selectedRegion){
 case 0:txt(11,124,"ROMA",gold);break;case 1:txt(11,124,"PARIGI",gold);break;case 2:txt(11,124,"TOKYO",gold);break;
 case 3:txt(11,124,"IL CAIRO",gold);break;case 4:txt(11,124,"LONDRA",gold);break;case 5:txt(11,124,"WASHINGTON",gold);break;
 case 6:txt(11,124,"BRASILIA",gold);break;case 7:txt(11,124,"BANGKOK",gold);break;default:txt(11,124,"ATENE",gold);break;}
 txt(94,124,"A ENTER B BACK",white);
}
static void battle(void){clear(RGB(9,17,25));r(0,88,240,72,RGB(6,13,18));disk(54,94,34,RGB(10,25,12));r(20,103,70,8,RGB(10,25,12));disk(183,54,23,RGB(19,25,13));disk(183,48,16,RGB(22,28,16));r(170,38,25,20,RGB(23,18,10));r(174,30,7,12,RGB(23,18,10));r(188,30,7,12,RGB(23,18,10));r(176,45,5,4,white);r(189,45,5,4,white);brillu(34,77);r(5,5,142,30,black);b(5,5,142,30,white);txt(12,11,"WILD DUNEFEN",white);txt(12,22,"HP",gold);r(34,22,100,5,RGB(3,6,7));r(34,22,wildHp*7,5,RGB(20,27,8));r(91,103,144,30,black);b(91,103,144,30,white);txt(98,109,"BRILLU",white);txt(98,120,"HP",gold);r(119,120,99,5,RGB(3,6,7));r(119,120,hp*4,5,RGB(7,25,12));r(5,138,230,18,black);b(5,138,230,18,gold);txt(12,144,"A ATTACK B RUN",white);}
static bool pressed(uint16_t k){return(keys&k)&&!(oldKeys&k);}
static void follower(void){int tx=px-17,ty=py+5;if(fx<tx)fx++;else if(fx>tx)fx--;if(fy<ty)fy++;else if(fy>ty)fy--;}
int main(void){irqInit();irqEnable(IRQ_VBLANK);REG_DISPCNT=MODE_3|BG2_ENABLE;while(1){VBlankIntrWait();oldKeys=keys;keys=(uint16_t)(~REG_KEYINPUT)&0x03ff;if(mapMode){if(pressed(KL)||pressed(KU))selectedRegion=(uint8_t)((selectedRegion+8)%9);if(pressed(KR)||pressed(KD))selectedRegion=(uint8_t)((selectedRegion+1)%9);if(pressed(KA)){currentRegion=selectedRegion;mapMode=false;px=116;py=78;fx=98;fy=90;messageTimer=60;}if(pressed(KB))mapMode=false;worldMap();}else if(mode==0){if(pressed(KS)){mapMode=true;selectedRegion=currentRegion;}if(pressed(KL)&&px>5)px-=2;if(pressed(KR)&&px<222)px+=2;if(pressed(KU)&&py>19)py-=2;if(pressed(KD)&&py<124)py+=2;if(keys&(KL|KR|KU|KD)){steps++;if(!(steps&1))follower();}if(pressed(KA)&&px<75&&py>30&&py<75){questDone=true;messageTimer=90;}if(pressed(KR)&&px>140&&py<65){mode=1;wildHp=14;hp=20;}if(messageTimer>0)messageTimer--;overworld();}else{if(pressed(KA)){wildHp-=4;if(wildHp<=0){mode=0;px=132;py=70;messageTimer=90;}}if(pressed(KB))mode=0;battle();}}return 0;}
