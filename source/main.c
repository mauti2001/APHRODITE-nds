#include <nds.h>
#include <nds/arm9/console.h>
#include <stdio.h>
#include <stdbool.h>

typedef enum { INTRO, TOWN, SHOP, WARDROBE, BATTLE } Scene;
static Scene scene = INTRO;
static int cursor = 0, coins = 120, balls = 5, outfit = 0;
static int starter = 0, hp = 60, enemy_hp = 34, x = 8, y = 6;
static const char *creatures[] = {"BRILLU", "IGNIX", "IDROLIX"};
static const char *clothes[] = {"VIANDANTE", "BOSCO", "AURORA"};

static void header(const char *s) {
    consoleClear();
    iprintf("\x1b[1;5HAPHRODITE");
    iprintf("\x1b[2;2HIL SEGRETO DELLE ORIGINI");
    iprintf("\x1b[4;1H--------------------------------");
    iprintf("\x1b[6;2H%s", s);
}
static void draw(void) {
    if (scene == INTRO) {
        header("SCEGLI IL TUO COMPAGNO");
        for (int i=0;i<3;i++) iprintf("\x1b[%d;4H%s %s", 10+i*2, cursor==i?">":" ", creatures[i]);
        iprintf("\x1b[19;1HSU/GIU scegli   A conferma");
    } else if (scene == TOWN) {
        header("AURALIA - CITTA' CENTRALE");
        iprintf("\x1b[7;1HMonete:%d  Sfere:%d",coins,balls);
        iprintf("\x1b[8;1HCompagno:%s  HP:%d/60",creatures[starter],hp);
        iprintf("\x1b[10;3H########################");
        iprintf("\x1b[11;3H#......[EMPORIO].......#");
        iprintf("\x1b[12;3H#......................#");
        iprintf("\x1b[13;3H#...[ATELIER]..........#");
        iprintf("\x1b[14;3H#......................#");
        iprintf("\x1b[15;3H#..........@...........#");
        iprintf("\x1b[16;3H########################");
        iprintf("\x1b[18;1HAbito:%s  Posizione:%d,%d",clothes[outfit],x,y);
        iprintf("\x1b[21;1HPAD muovi  A entra  X sfida");
    } else if (scene == SHOP) {
        header("EMPORIO DELLE SFERE");
        iprintf("\x1b[10;2H%s 5 sfere - 80 monete",cursor==0?">":" ");
        iprintf("\x1b[12;2H%s Cura compagno - 30 monete",cursor==1?">":" ");
        iprintf("\x1b[14;2H%s Esci",cursor==2?">":" ");
        iprintf("\x1b[18;1HMonete:%d  Sfere:%d",coins,balls);
        iprintf("\x1b[21;1HA scegli  B indietro");
    } else if (scene == WARDROBE) {
        header("ATELIER AURORA");
        for(int i=0;i<3;i++) iprintf("\x1b[%d;2H%s %s",10+i*2,cursor==i?">":" ",clothes[i]);
        iprintf("\x1b[18;1HAbito attuale: %s",clothes[outfit]);
        iprintf("\x1b[21;1HA indossa  B indietro");
    } else {
        header("INCONTRO SELVATICO");
        iprintf("\x1b[9;2HCreatura selvatica HP:%d/34",enemy_hp);
        iprintf("\x1b[11;2H%s HP:%d/60",creatures[starter],hp);
        iprintf("\x1b[14;2H%s Attacca",cursor==0?">":" ");
        iprintf("\x1b[16;2H%s Usa sfera (%d)",cursor==1?">":" ",balls);
        iprintf("\x1b[18;2H%s Fuggi",cursor==2?">":" ");
        iprintf("\x1b[21;1HA scegli  B indietro");
    }
}
int main(void) {
    videoSetMode(MODE_0_2D);
    videoSetModeSub(MODE_0_2D);
    consoleDemoInit();
    while (1) {
        scanKeys();
        u16 k=keysDown();
        if (scene==INTRO || scene==SHOP || scene==WARDROBE || scene==BATTLE) {
            if(k&KEY_UP) cursor=(cursor+2)%3;
            if(k&KEY_DOWN) cursor=(cursor+1)%3;
            if(k&KEY_B) { scene=TOWN; cursor=0; }
            if(k&KEY_A) {
                if(scene==INTRO){starter=cursor;scene=TOWN;cursor=0;}
                else if(scene==SHOP){
                    if(cursor==0 && coins>=80){coins-=80;balls+=5;}
                    if(cursor==1 && coins>=30){coins-=30;hp=60;}
                    if(cursor==2)scene=TOWN;
                } else if(scene==WARDROBE){
                    int cost[3]={0,40,60};
                    if(cursor==outfit || coins>=cost[cursor]){if(cursor!=outfit)coins-=cost[cursor];outfit=cursor;}
                } else {
                    if(cursor==0){enemy_hp-=16;if(enemy_hp<=0){coins+=25;scene=TOWN;}else hp-=6;}
                    else if(cursor==1 && balls>0){balls--;if(enemy_hp<=18){coins+=10;scene=TOWN;}else hp-=5;}
                    else if(cursor==2)scene=TOWN;
                    if(hp<=0){hp=60;scene=TOWN;}
                }
            }
        } else {
            if(k&KEY_UP && y>0)y--;
            if(k&KEY_DOWN && y<12)y++;
            if(k&KEY_LEFT && x>0)x--;
            if(k&KEY_RIGHT && x<20)x++;
            if(k&KEY_X){scene=BATTLE;cursor=0;enemy_hp=34;}
            if(k&KEY_A){
                if(y<=3 && x>=10){scene=SHOP;cursor=0;}
                else if(y>=4 && y<=7 && x<10){scene=WARDROBE;cursor=outfit;}
                else {scene=BATTLE;cursor=0;enemy_hp=34;}
            }
        }
        draw();
        swiWaitForVBlank();
    }
    return 0;
}