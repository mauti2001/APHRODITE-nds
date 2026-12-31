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
 /* Building footprints: leave a clear entrance in front of every door. */
 if(x>12&&x<78&&y>12&&y<70) return 1;
 if(x>178&&x<244&&y>12&&y<70) return 1;
 if(x>12&&x<78&&y>119&&y<179) return 1;
 if(x>178&&x<244&&y>119&&y<179) return 1;
 /* Dense tree belts at the far edges of the town. */
 if((x<27||x>229)&&y<74) return 1;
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
 /* Continuous turf base: no visible 32-pixel checkerboard seams. */
 rect(0,0,256,192,C(7,18,6));
 /* Dappled grass: varied blades, tiny flowers and darker ground patches. */
 for(int y=0;y<192;y+=4) for(int x=0;x<256;x+=4){
  unsigned int n=(unsigned int)(x*37+y*71+(x*y*3)+city*97);
  if((n%5)==0) rect(x+(n%3),y+(n%2),2,1,C(9,21,7));
  if((n%11)==0) rect(x+2,y+1,2,2,C(5,15,5));
  if((n%47)==0) rect(x+1,y+2,2,2,C(22,19,10));
 }
 /* A broad paved avenue with a softer verge and no tile seams. */
 rect(0,77,256,39,C(12,18,12));
 rect(0,80,256,33,C(22,18,12));
 for(int x=5;x<256;x+=22){
  rect(x,82,2,2,C(25,21,15)); rect(x+8,107,3,2,C(18,15,11));
 }
 /* Cross street and a small central square. */
 rect(108,0,40,192,C(12,18,12));
 rect(111,0,34,192,C(22,18,12));
 rect(113,79,30,34,C(24,20,14));
 rect(116,82,24,28,C(26,22,16));
 /* Kerbs, grass verges and paving highlights. */
 line(0,76,255,76,C(4,14,5)); line(0,116,255,116,C(4,14,5));
 line(107,0,107,191,C(4,14,5)); line(148,0,148,191,C(4,14,5));
 line(0,79,255,79,C(17,27,10)); line(0,113,255,113,C(17,27,10));
 line(111,0,111,191,C(17,27,10)); line(145,0,145,191,C(17,27,10));
 /* Small paving stones in the plaza, not a rigid grid. */
 for(int i=0;i<5;i++){line(117+i*5,85,117+i*5,107,C(21,18,13));}
 line(117,94,139,94,C(21,18,13));
}
static void flower(int x,int y,u16 colour){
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
static void drawTown(void){
 ground();
 /* A more natural tree line: staggered crowns, not square green blocks. */
 tree(0,0); tree(27,0); tree(55,0); tree(83,0); tree(173,0); tree(201,0); tree(229,0);
 tree(0,142); tree(28,146); tree(57,142); tree(174,145); tree(202,141); tree(230,146);
 tree(0,55); tree(229,54); tree(0,111); tree(229,111);
 /* Low garden borders and small planted beds around each home. */
 for(int x=82;x<108;x+=7){shrub(x,28);shrub(x,145);}
 for(int x=154;x<178;x+=7){shrub(x,28);shrub(x,145);}
 line(82,42,104,42,C(4,12,5)); line(153,42,176,42,C(4,12,5));
 line(82,156,104,156,C(4,12,5)); line(153,156,176,156,C(4,12,5));
 /* Landscaped gardens, hedges and flower clusters around the homes. */
 shrub(82,24); shrub(96,25); shrub(157,24); shrub(171,25);
 shrub(82,151); shrub(96,151); shrub(157,151); shrub(171,151);
 flower(84,69,C(29,12,14)); flower(94,66,C(27,25,8)); flower(101,70,C(12,18,30));
 flower(154,65,C(12,18,30)); flower(164,68,C(29,12,14)); flower(173,70,C(27,25,8));
 flower(84,121,C(29,12,14)); flower(96,125,C(27,25,8)); flower(164,124,C(12,18,30));
 flower(88,47,C(28,22,15)); flower(98,51,C(28,22,15)); flower(159,47,C(28,22,15));
 flower(169,51,C(28,22,15)); flower(88,164,C(28,22,15)); flower(169,165,C(28,22,15));
 /* Four neighbourhood buildings frame a real central street. */
 blitSprite(14,12,64,64,house_red);
 blitSprite(178,12,64,64,house_blue);
 blitSprite(14,116,64,64,house_yellow);
 blitSprite(178,116,64,64,house_red);
 /* Small street details and town life. */
 lamp(101,72); lamp(151,116); lamp(220,82);
 signpost(105,139);
 rect(83,83,17,3,C(10,13,9)); rect(85,86,13,2,C(18,15,10)); /* bench */
 rect(158,83,17,3,C(10,13,9)); rect(160,86,13,2,C(18,15,10));
 npc(91,96,C(8,17,25)); npc(164,96,C(23,12,5));
 /* City-specific accents: each destination now has its own identity. */
 if(city==1){ /* Roma: warm stone and civic banners */ rect(118,77,20,2,C(27,18,10)); flower(125,94,C(28,18,8)); }
 else if(city==2){ /* Parigi: lilac flower beds */ flower(119,69,C(23,12,28)); flower(133,69,C(23,12,28)); }
 else if(city==3){ /* Tokyo: cherry-blossom accents */ flower(118,121,C(31,20,25)); flower(135,121,C(31,20,25)); }
 else if(city==4){ /* Il Cairo: oasis details */ rect(118,87,20,3,C(8,18,23)); rect(121,90,14,2,C(10,22,27)); }
 else if(city==5){ /* Londra: classic street lamps */ lamp(82,76); lamp(166,116); }
 else if(city==6){ /* Washington: formal green square */ shrub(118,67); shrub(132,67); }
 else if(city==7){ /* Brasilia: tropical flower beds */ flower(118,125,C(30,18,5)); flower(135,125,C(10,20,29)); }
 else if(city==8){ /* Bangkok: golden plaza */ rect(119,88,18,2,C(29,23,9)); }
 else if(city==9){ /* Atene: marble-like plaza */ rect(118,86,20,2,C(26,26,22)); rect(118,106,20,2,C(26,26,22)); }
 else if(city==10){ /* New York: bright avenue markings */ line(127,80,127,112,C(25,24,17)); line(128,80,128,112,C(25,24,17)); }
 player();
 /* Top-screen location strip. */
 rect(5,5,246,15,C(2,5,8));
}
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
   int nx=px,ny=py; if(k&KEY_UP)ny-=3;if(k&KEY_DOWN)ny+=3;if(k&KEY_LEFT)nx-=3;if(k&KEY_RIGHT)nx+=3; if(!blocked(nx,ny)){px=nx;py=ny;}
   if(k&KEY_X){mode=2;cursor=0;}
   if(k&KEY_A){int b=buildingAtPlayer();if(b==0){mode=4;cursor=0;}else if(b==1){mode=9;cursor=0;}else if(b==2){mode=5;cursor=outfit;}else if(b==3){hp=60;mode=9;cursor=1;}else if(py>=80&&py<=115){mode=3;enemy=34;cursor=0;}}
  }else if(mode==2){if(k&KEY_UP)cursor=(cursor+10)%11;if(k&KEY_DOWN)cursor=(cursor+1)%11;if(k&KEY_A){city=cursor;mode=1;px=120;py=142;}if(k&KEY_B)mode=1;}
  else if(mode==4){if(k&KEY_UP)cursor=(cursor+2)%3;if(k&KEY_DOWN)cursor=(cursor+1)%3;if(k&KEY_A){if(cursor==0&&coins>=80){coins-=80;balls+=5;}else if(cursor==1&&coins>=30){coins-=30;hp=60;}else mode=1;}if(k&KEY_B)mode=1;}
  else if(mode==5){if(k&KEY_UP)cursor=(cursor+2)%3;if(k&KEY_DOWN)cursor=(cursor+1)%3;if(k&KEY_A){int cost[3]={0,40,60};if(cursor==outfit||coins>=cost[cursor]){if(cursor!=outfit)coins-=cost[cursor];outfit=cursor;}}if(k&KEY_B)mode=1;}
  else if(mode==7){if(k&KEY_UP)cursor=(cursor+3)%4;if(k&KEY_DOWN)cursor=(cursor+1)%4;if(k&KEY_A){if(cursor==0)mode=1;else if(cursor==1)mode=8;else if(cursor==2){hp=60;mode=1;}else{mode=6;storyPage=0;}}if(k&KEY_B)mode=1;}
  else if(mode==8){if(k&KEY_B||k&KEY_A)mode=1;}
  else if(mode==9){if(k&KEY_A||k&KEY_B)mode=1;}
  else if(mode==3){if(k&KEY_UP)cursor=(cursor+2)%3;if(k&KEY_DOWN)cursor=(cursor+1)%3;if(k&KEY_A){if(cursor==0){enemy-=16;hp-=6;if(enemy<=0){wins++;coins+=25;mode=1;}}else if(cursor==1&&balls>0){balls--;if(enemy<=22){caught++;mode=1;}else hp-=5;}else mode=1;if(hp<=0){hp=60;mode=1;}}if(k&KEY_B)mode=1;}
  if(redraw){
  render();consoleClear();
  if(mode==0){printf("\x1b[2;5HAPHRODITE");printf("\x1b[5;3HIL SEGRETO DELLE ORIGINI");printf("\x1b[10;3HScegli il compagno:");for(int i=0;i<3;i++)printf("\x1b[%d;4H%s %s",13+i*2,cursor==i?">":" ",creatures[i]);printf("\x1b[21;2HA conferma");}
  else if(mode==1){printf("\x1b[1;2H%s  MONETE:%d  SFERE:%d",cities[city],coins,balls);printf("\x1b[4;2H%s  HP:%d/60  ABITO:%d",creatures[starter],hp,outfit+1);printf("\x1b[7;2HA vicino a una porta: interagisci");printf("\x1b[10;2HX: viaggio tra le citta'");printf("\x1b[13;2HSTART: pausa   Y: diario");printf("\x1b[18;2HVittorie:%d  Catture:%d",wins,caught);}
  else if(mode==2){printf("\x1b[2;4HVIAGGIO - SCEGLI CITTA'");for(int i=0;i<11;i++)printf("\x1b[%d;2H%s %s",5+i*1.5,cursor==i?">":" ",cities[i]);printf("\x1b[22;2HA viaggia  B indietro");}
  else if(mode==4){printf("\x1b[3;4HEMPORIO DELLE SFERE");printf("\x1b[8;2H%s 5 sfere - 80 monete",cursor==0?">":" ");printf("\x1b[11;2H%s Cura - 30 monete",cursor==1?">":" ");printf("\x1b[14;2H%s Esci",cursor==2?">":" ");printf("\x1b[19;2HMonete:%d  Sfere:%d",coins,balls);}
  else if(mode==5){printf("\x1b[3;4HATELIER AURORA");for(int i=0;i<3;i++)printf("\x1b[%d;2H%s Abito %d",8+i*3,cursor==i?">":" ",i+1);printf("\x1b[19;2HMonete:%d",coins);}
  else if(mode==9){printf("\x1b[3;4HCENTRO AURALIA");printf("\x1b[7;2HLa tua squadra e in salute.");printf("\x1b[10;2HLe creature ti aspettano!");printf("\x1b[15;2HA o B per uscire");}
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
