#include <nds.h>
#include <stdio.h>
#include <stdbool.h>

typedef enum { INTRO, TOWN, SHOP, WARDROBE, BATTLE, TEAM } Scene;
static Scene scene = INTRO;
static int cursor = 0, coins = 120, balls = 5, outfit = 0;
static int starter = 0, hp = 60, enemy_hp = 34, x = 10, y = 5;
static int wins = 0, caught = 0;
static const char *creatures[] = {"BRILLU", "IGNIX", "IDROLIX"};
static const char *clothes[] = {"VIANDANTE", "BOSCO", "AURORA"};
static const char *wild[] = {"MUSCHIO", "FOLGORE", "RIVULO"};

static void header(const char *s) {
    consoleClear();
    printf("\x1b[1;5HAPHRODITE");
    printf("\x1b[2;2HIL SEGRETO DELLE ORIGINI");
    printf("\x1b[4;1H--------------------------------");
    printf("\x1b[6;2H%s", s);
}

static void draw(void) {
    int row;
    if (scene == INTRO) {
        header("IL TUO VIAGGIO INIZIA");
        printf("\x1b[8;2HScegli il compagno:");
        for (int i=0;i<3;i++) printf("\x1b[%d;4H%s %s", 11+i*2, cursor==i?">":" ", creatures[i]);
        printf("\x1b[19;1HSU/GIU scegli   A conferma");
    } else if (scene == TOWN) {
        header("AURALIA - CITTA' CENTRALE");
        printf("\x1b[7;1HMonete:%d  Sfere:%d",coins,balls);
        printf("\x1b[8;1H%s HP:%d/60  Abito:%s",creatures[starter],hp,clothes[outfit]);
        printf("\x1b[10;3H########################");
        for (row=0; row<5; row++) {
            printf("\x1b[%d;3H#",11+row);
            for (int col=0; col<22; col++) {
                int px=col, py=row;
                char c='.';
                if (py==0 && px>=8 && px<=17) c='E';
                if (py==2 && px>=2 && px<=11) c='A';
                if (px==x && py==y) c='@';
                printf("%c",c);
            }
            printf("#");
        }
        printf("\x1b[16;3H########################");
        printf("\x1b[18;1HE Emporio  A Atelier  X Esplora");
        printf("\x1b[20;1HVittorie:%d  Creature catturate:%d",wins,caught);
        printf("\x1b[22;1HPAD muovi  A interagisci  X sfida");
    } else if (scene == SHOP) {
        header("EMPORIO DELLE SFERE");
        printf("\x1b[9;2H%s 5 sfere - 80 monete",cursor==0?">":" ");
        printf("\x1b[11;2H%s Cura compagno - 30 monete",cursor==1?">":" ");
        printf("\x1b[13;2H%s Esci",cursor==2?">":" ");
        printf("\x1b[17;1HMonete:%d  Sfere:%d",coins,balls);
        printf("\x1b[21;1HA scegli  B indietro");
    } else if (scene == WARDROBE) {
        header("ATELIER AURORA");
        printf("\x1b[8;2HScegli un abito:");
        for(int i=0;i<3;i++) printf("\x1b[%d;2H%s %s",11+i*2,cursor==i?">":" ",clothes[i]);
        printf("\x1b[18;1HAbito attuale: %s",clothes[outfit]);
        printf("\x1b[21;1HA indossa  B indietro");
    } else if (scene == BATTLE) {
        header("INCONTRO SELVATICO");
        printf("\x1b[8;2HUna creatura appare!");
        printf("\x1b[10;2H%s HP:%d/34",wild[(wins+caught)%3],enemy_hp);
        printf("\x1b[12;2H%s HP:%d/60",creatures[starter],hp);
        printf("\x1b[15;2H%s Attacca",cursor==0?">":" ");
        printf("\x1b[17;2H%s Usa sfera (%d)",cursor==1?">":" ",balls);
        printf("\x1b[19;2H%s Fuggi",cursor==2?">":" ");
        printf("\x1b[22;1HA scegli  B fuggi");
    } else {
        header("LA TUA SQUADRA");
        printf("\x1b[10;2H1. %s  HP:%d/60",creatures[starter],hp);
        printf("\x1b[13;2HCreature catturate: %d",caught);
        printf("\x1b[17;2HVittorie: %d",wins);
        printf("\x1b[21;1HB torna ad Auralia");
    }
}

int main(void) {
    videoSetMode(MODE_0_2D);
    videoSetModeSub(MODE_0_2D);
    consoleDemoInit();
    draw();
    while (pmMainLoop()) {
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
                    else if(cursor==1 && coins>=30){coins-=30;hp=60;}
                    else if(cursor==2){scene=TOWN;cursor=0;}
                } else if(scene==WARDROBE){
                    int cost[3]={0,40,60};
                    if(cursor==outfit || coins>=cost[cursor]){if(cursor!=outfit)coins-=cost[cursor];outfit=cursor;}
                } else {
                    if(cursor==0){
                        enemy_hp-=16;
                        if(enemy_hp<=0){wins++;coins+=25;scene=TOWN;cursor=0;}
                        else hp-=6;
                    } else if(cursor==1 && balls>0){
                        balls--;
                        if(enemy_hp<=22){caught++;coins+=10;scene=TOWN;cursor=0;}
                        else hp-=5;
                    } else if(cursor==2){scene=TOWN;cursor=0;}
                    if(hp<=0){hp=60;scene=TOWN;cursor=0;}
                }
            }
        } else if(scene==TEAM) {
            if(k&(KEY_B|KEY_A|KEY_X)){scene=TOWN;}
        } else {
            if(k&KEY_UP && y>0)y--;
            if(k&KEY_DOWN && y<4)y++;
            if(k&KEY_LEFT && x>0)x--;
            if(k&KEY_RIGHT && x<21)x++;
            if(k&KEY_X){scene=TEAM;}
            if(k&KEY_A){
                if(y<=1 && x>=7 && x<=16){scene=SHOP;cursor=0;}
                else if(y>=2 && x<=11){scene=WARDROBE;cursor=outfit;}
                else {scene=BATTLE;cursor=0;enemy_hp=34;hp=hp>0?hp:60;}
            }
        }
        draw();
        swiWaitForVBlank();
    }
    return 0;
}
