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
static int mode=6, cursor=0, hp=60, enemy=34, wins=0, caught=0, storyPage=0;
static const char *cities[]={"AURALIA","ROMA","PARIGI","TOKYO","IL CAIRO","LONDRA","WASHINGTON","BRASILIA","BANGKOK","ATENE","NEW YORK - LEGA"};
static const char *creatures[]={"BRILLU","IGNIX","IDROLIX"};
static const char *wild[]={"MUSCHIO","FOLGORE","RIVULO"};
static const char *storyTitle[]={"PROLOGO - IL SEGNALE","IL PROFESSORE","LE TRE CREATURE","UNA MAPPA SPEZZATA","LA PROMESSA"};
static const char *storyText[]={"Da secoli, le creature vivono\nnascoste tra le regioni.","Stanotte un'antica luce ha\nattraversato il cielo di Auralia.\nIl professor Elio ti sta cercando.","Tre compagni custodiscono\nenergie diverse. La loro origine\ne' legata a un segreto perduto.","Undici citta' sono segnate sulla\nmappa. In ognuna si nasconde\nuna traccia delle Origini.","Scegli il tuo compagno. Il viaggio\ncomincia oggi: scopri chi ha\nrisvegliato il segnale."};


static void blitSprite(int x,int y,int w,int h,const u16 *pixels){
 for(int j=0;j<h;j++) for(int i=0;i<w;i++) { u16 p=pixels[j*w+i]; if((p&0x8000) && x+i>=0 && x+i<W && y+j>=0 && y+j<H) fb[(y+j)*256+x+i]=p&0x7fff; }
}

static void rect(int x,int y,int w,int h,u16 c){ for(int j=0;j<h;j++) for(int i=0;i<w;i++) if(x+i>=0&&x+i<W&&y+j>=0&&y+j<H) fb[(y+j)*256+x+i]=c; }
static void line(int x0,int y0,int x1,int y1,u16 c){int dx=abs(x1-x0),sx=x0<x1?1:-1,dy=-abs(y1-y0),sy=y0<y1?1:-1,err=dx+dy;for(;;){if(x0>=0&&x0<W&&y0>=0&&y0<H)fb[y0*256+x0]=c;if(x0==x1&&y0==y1)break;int e=2*err;if(e>=dy){err+=dy;x0+=sx;}if(e<=dx){err+=dx;y0+=sy;}}}
static void tree(int x,int y){rect(x+5,y+18,6,12,C(10,12,7));rect(x,y+5,16,16,C(3,17,5));rect(x+3,y,11,15,C(5,22,7));rect(x+5,y+3,4,4,C(10,27,9));}
static void house(int x,int y,u16 roof,u16 wall){rect(x,y+17,52,34,C(7,7,6));rect(x+3,y+20,46,28,wall);rect(x-2,y+9,56,14,roof);rect(x+21,y+32,11,19,C(8,10,14));rect(x+7,y+27,10,9,C(17,24,28));rect(x+36,y+27,10,9,C(17,24,28));line(x+1,y+21,x+1,y+48,C(25,25,20));}
static void player(void){ blitSprite(px-16,py-39,32,40,player_front); if(outfit==1) rect(px-9,py-15,18,8,C(4,20,10)); if(outfit==2) rect(px-9,py-15,18,8,C(20,8,22)); }
static void ground(void){rect(0,0,W,H,C(10,19,10));for(int y=0;y<H;y+=16)for(int x=0;x<W;x+=16){rect(x,y,15,15,((x/16+y/16)%2)?C(10,20,10):C(9,18,9));if((x*3+y*5)%7==0)rect(x+4,y+5,2,2,C(13,24,12));}rect(0,94,256,58,C(22,18,12));rect(0,99,256,48,C(23,19,13));for(int x=0;x<256;x+=24)rect(x,120,12,2,C(27,24,17));rect(0,0,256,5,C(4,12,5));}
static void drawTown(void){ground();tree(8,22);tree(218,18);tree(230,68);tree(15,154);house(24,22,C(23,7,6),C(24,18,12));house(180,22,C(4,12,24),C(23,18,12));house(28,108,C(20,8,20),C(23,18,12));house(180,108,C(20,13,4),C(23,18,12));rect(42,70,172,3,C(29,25,17));rect(42,70,3,45,C(29,25,17));rect(211,70,3,45,C(29,25,17));rect(103,14,50,5,C(30,26,17));player();rect(5,5,246,15,C(2,5,8));}
static void drawBattle(void){rect(0,0,256,192,C(13,20,28));rect(0,102,256,90,C(5,17,8));rect(0,92,256,12,C(9,25,12));rect(20,35,75,5,C(2,3,4));rect(20,40,75,22,C(22,24,18));rect(25,45,65,5,C(9,20,10));rect(161,110,75,5,C(2,3,4));rect(161,115,75,22,C(22,24,18));rect(166,120,65,5,C(9,20,10));}
static void drawCreature(int x,int y,int kind){const u16 *s=kind==0?creature_green:(kind==1?creature_fire:creature_water);blitSprite(x-24,y-24,48,48,s);}
static void render(void){if(mode==3){drawBattle();drawCreature(190,72,(wins+caught)%3);drawCreature(65,145,starter);}else drawTown();}

int main(void){
 videoSetMode(MODE_FB0); vramSetBankA(VRAM_A_LCD); videoSetModeSub(MODE_0_2D); fb=(u16*)VRAM_A; consoleInit(NULL,0,BgType_Text4bpp,BgSize_T_256x256,31,0,false,true);
 int redraw=1;
 while(1){
  scanKeys();u16 k=keysDownRepeat();
  if(k) redraw=1;
  if(mode==6){if(k&(KEY_A|KEY_START)){storyPage++;if(storyPage>=5){mode=0;cursor=0;}}if(k&KEY_B){mode=0;cursor=0;}}
  else if(mode==0){if(k&KEY_UP)cursor=(cursor+2)%3;if(k&KEY_DOWN)cursor=(cursor+1)%3;if(k&KEY_A){starter=cursor;mode=1;}}
  else if(mode==1){
   if(k&KEY_START){mode=7;cursor=0;} if(k&KEY_Y){mode=8;}
   if(k&KEY_UP)py-=4;if(k&KEY_DOWN)py+=4;if(k&KEY_LEFT)px-=4;if(k&KEY_RIGHT)px+=4;
   if(px<8)px=8;if(px>248)px=248;if(py<25)py=25;if(py>183)py=183;
   if(k&KEY_X){mode=2;cursor=0;}
   if(k&KEY_A){if(py<90&&px<105){mode=4;cursor=0;}else if(py>95&&px<105){mode=5;cursor=outfit;}else if(px>165&&py<90){hp=60;}else if(py>80&&px>105&&px<165){mode=3;enemy=34;cursor=0;}}
  }else if(mode==2){if(k&KEY_UP)cursor=(cursor+10)%11;if(k&KEY_DOWN)cursor=(cursor+1)%11;if(k&KEY_A){city=cursor;mode=1;px=120;py=142;}if(k&KEY_B)mode=1;}
  else if(mode==4){if(k&KEY_UP)cursor=(cursor+2)%3;if(k&KEY_DOWN)cursor=(cursor+1)%3;if(k&KEY_A){if(cursor==0&&coins>=80){coins-=80;balls+=5;}else if(cursor==1&&coins>=30){coins-=30;hp=60;}else mode=1;}if(k&KEY_B)mode=1;}
  else if(mode==5){if(k&KEY_UP)cursor=(cursor+2)%3;if(k&KEY_DOWN)cursor=(cursor+1)%3;if(k&KEY_A){int cost[3]={0,40,60};if(cursor==outfit||coins>=cost[cursor]){if(cursor!=outfit)coins-=cost[cursor];outfit=cursor;}}if(k&KEY_B)mode=1;}
  else if(mode==7){if(k&KEY_UP)cursor=(cursor+3)%4;if(k&KEY_DOWN)cursor=(cursor+1)%4;if(k&KEY_A){if(cursor==0)mode=1;else if(cursor==1)mode=8;else if(cursor==2){hp=60;mode=1;}else{mode=6;storyPage=0;}}if(k&KEY_B)mode=1;}
  else if(mode==8){if(k&KEY_UP||k&KEY_LEFT)cursor=(cursor+2)%3;if(k&KEY_DOWN||k&KEY_RIGHT)cursor=(cursor+1)%3;if(k&KEY_B||k&KEY_A)mode=1;}
  else if(mode==3){if(k&KEY_UP)cursor=(cursor+2)%3;if(k&KEY_DOWN)cursor=(cursor+1)%3;if(k&KEY_A){if(cursor==0){enemy-=16;hp-=6;if(enemy<=0){wins++;coins+=25;mode=1;}}else if(cursor==1&&balls>0){balls--;if(enemy<=22){caught++;mode=1;}else hp-=5;}else mode=1;if(hp<=0){hp=60;mode=1;}}if(k&KEY_B)mode=1;}
  if(redraw){
  render();consoleClear();
  if(mode==0){printf("\x1b[2;5HAPHRODITE");printf("\x1b[5;3HIL SEGRETO DELLE ORIGINI");printf("\x1b[10;3HScegli il compagno:");for(int i=0;i<3;i++)printf("\x1b[%d;4H%s %s",13+i*2,cursor==i?">":" ",creatures[i]);printf("\x1b[21;2HA conferma");}
  else if(mode==1){printf("\x1b[1;2H%s  MONETE:%d  SFERE:%d",cities[city],coins,balls);printf("\x1b[4;2H%s  HP:%d/60  ABITO:%d",creatures[starter],hp,outfit+1);printf("\x1b[7;2HA interagisci con gli edifici");printf("\x1b[10;2HX: viaggio tra le citta'");printf("\x1b[13;2HSTART: pausa   Y: diario");printf("\x1b[18;2HVittorie:%d  Catture:%d",wins,caught);}
  else if(mode==2){printf("\x1b[2;4HVIAGGIO - SCEGLI CITTA'");for(int i=0;i<11;i++)printf("\x1b[%d;2H%s %s",5+i*1.5,cursor==i?">":" ",cities[i]);printf("\x1b[22;2HA viaggia  B indietro");}
  else if(mode==4){printf("\x1b[3;4HEMPORIO DELLE SFERE");printf("\x1b[8;2H%s 5 sfere - 80 monete",cursor==0?">":" ");printf("\x1b[11;2H%s Cura - 30 monete",cursor==1?">":" ");printf("\x1b[14;2H%s Esci",cursor==2?">":" ");printf("\x1b[19;2HMonete:%d  Sfere:%d",coins,balls);}
  else if(mode==5){printf("\x1b[3;4HATELIER AURORA");for(int i=0;i<3;i++)printf("\x1b[%d;2H%s Abito %d",8+i*3,cursor==i?">":" ",i+1);printf("\x1b[19;2HMonete:%d",coins);}
  else if(mode==7){printf("\x1b[2;5HPAUSA - APHRODITE");printf("\x1b[6;3H%s Continua",cursor==0?">":" ");printf("\x1b[9;3H%s Diario e squadra",cursor==1?">":" ");printf("\x1b[12;3H%s Ripristina HP",cursor==2?">":" ");printf("\x1b[15;3H%s Torna al prologo",cursor==3?">":" ");printf("\x1b[21;2HA conferma  B indietro");}
  else if(mode==8){printf("\x1b[2;5HDIARIO DI VIAGGIO");printf("\x1b[5;2HCitta: %s",cities[city]);printf("\x1b[8;2HCompagno: %s",creatures[starter]);printf("\x1b[11;2HVittorie: %d  Catture: %d",wins,caught);printf("\x1b[14;2HMonete: %d  Sfere: %d",coins,balls);printf("\x1b[17;2HHP: %d/60  Abito: %d",hp,outfit+1);printf("\x1b[21;2HA/B indietro");}
  else {printf("\x1b[2;4HINCONTRO SELVATICO");printf("\x1b[5;2H%s  HP:%d",wild[(wins+caught)%3],enemy);printf("\x1b[10;2H%s  HP:%d",creatures[starter],hp);printf("\x1b[16;2H%s Attacca",cursor==0?">":" ");printf("\x1b[18;2H%s Usa sfera (%d)",cursor==1?">":" ",balls);printf("\x1b[20;2H%s Fuggi",cursor==2?">":" ");}
  redraw=0;
  }
  swiWaitForVBlank();
 }
 return 0;
}
