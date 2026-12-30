#include <nds.h>
#include <stdio.h>
#include <string.h>

typedef enum { MODE_INTRO, MODE_CITY, MODE_BATTLE, MODE_MENU } Mode;
typedef struct { const char *name; int hp, maxhp, power, type; } Creature;

static Mode mode = MODE_INTRO;
static int px = 12, py = 9, coins = 120, spheres = 5, teamCount = 1;
static int starter = 0, selected = 0, battleTurn = 0, enemyHp = 34;
static int captured = 0, megaUnlocked = 0;
static const char *starterNames[3] = {"Brillu", "Ignix", "Idrolix"};
static const char *starterTypes[3] = {"ERBA", "FUOCO", "ACQUA"};
static const char *enemyNames[3] = {"Muschio", "Flaria", "Rivolo"};
static Creature team[3];

static void header(const char *sub) {
    consoleClear();
    iprintf("\x1b[2J");
    iprintf("================================\n");
    iprintf("             APHRODITE\n");
    iprintf("       IL SEGRETO DELLE ORIGINI\n");
    iprintf("================================\n");
    iprintf("%s\n\n", sub);
}
static void draw_intro(void) {
    header("NUOVA AVVENTURA");
    iprintf("Il Cuore Primordiale si e' spezzato.\n");
    iprintf("Nove frammenti sono dispersi nel mondo.\n");
    iprintf("L'organizzazione ECLISSI li cerca...\n\n");
    iprintf("Scegli il tuo compagno iniziale:\n\n");
    for (int i=0;i<3;i++)
        iprintf("%s %s  [%s]\n", selected==i?">":" ", starterNames[i], starterTypes[i]);
    iprintf("\nSU/GIU: scegli   A: conferma\n");
}
static void draw_city(void) {
    header("AURALIA - PIAZZA CENTRALE");
    iprintf("Monete: %d   Sfere: %d\n", coins, spheres);
    iprintf("Compagno: %s  HP %d/%d\n\n", team[0].name, team[0].hp, team[0].maxhp);
    iprintf("  [BOSCO]       [NEGOZIO SFERE]\n");
    iprintf("       ||          ||\n");
    iprintf("  +--------------------------+\n");
    iprintf("  |  ATELIER AURORA          |\n");
    iprintf("  |                          |\n");
    iprintf("  |       PIAZZA             |\n");
    iprintf("  |     [FONTANA]            |\n");
    iprintf("  |                          |\n");
    iprintf("  | CENTRO CREATURE          |\n");
    iprintf("  +--------------------------+\n\n");
    iprintf("Posizione: %d,%d\n", px, py);
    iprintf("PAD: muovi   A: interagisci   X: menu\n");
    iprintf("Raggiungi il bosco a nord per incontrare creature.\n");
}
static void draw_battle(void) {
    header("INCONTRO SELVATICO");
    iprintf("AVVERSARIO: %s\n", enemyNames[battleTurn%3]);
    iprintf("HP nemico: %d/34\n\n", enemyHp);
    iprintf("%s  HP: %d/%d\n\n", team[0].name, team[0].hp, team[0].maxhp);
    iprintf("%s\n", selected==0?"> Attacco foglia":"  Attacco foglia");
    iprintf("%s\n", selected==1?"> Mossa rapida":"  Mossa rapida");
    iprintf("%s\n", selected==2?"> Usa sfera":"  Usa sfera");
    iprintf("%s\n", selected==3?"> Fuggi":"  Fuggi");
    iprintf("\nSU/GIU: scegli   A: esegui\n");
}
static void draw_menu(void) {
    header("DIARIO / SQUADRA");
    iprintf("Allenatore di Auralia\n");
    iprintf("Monete: %d   Sfere: %d\n\n", coins, spheres);
    iprintf("Squadra:\n");
    for(int i=0;i<teamCount;i++) iprintf("- %s (%s) HP %d/%d\n",team[i].name,starterTypes[starter],team[i].hp,team[i].maxhp);
    iprintf("\nX o B: torna alla citta'\n");
}
static void start_battle(void) { mode=MODE_BATTLE; selected=0; enemyHp=34; }

int main(void) {
    consoleDemoInit();
    while(1) {
        scanKeys();
        int k=keysDown();
        if(mode==MODE_INTRO) {
            if(k&KEY_UP) selected=(selected+2)%3;
            if(k&KEY_DOWN) selected=(selected+1)%3;
            if(k&KEY_A) {
                starter=selected;
                team[0]=(Creature){starterNames[starter],60,60,14,starter};
                mode=MODE_CITY; selected=0;
            }
            draw_intro();
        } else if(mode==MODE_CITY) {
            if(k&KEY_UP && py>0) py--;
            if(k&KEY_DOWN && py<18) py++;
            if(k&KEY_LEFT && px>0) px--;
            if(k&KEY_RIGHT && px<28) px++;
            if(k&KEY_X) mode=MODE_MENU;
            if(k&KEY_A) {
                if(py<=3) start_battle();
                else if(px>=20 && py>=7 && py<=11) { if(coins>=20){coins-=20;spheres++;} }
                else if(px<=5 && py>=12) { team[0].hp=team[0].maxhp; }
                else if(px>=10 && px<=18 && py>=5 && py<=7) { /* atelier: outfit choice placeholder */ }
            }
            draw_city();
        } else if(mode==MODE_BATTLE) {
            if(k&KEY_UP) selected=(selected+3)%4;
            if(k&KEY_DOWN) selected=(selected+1)%4;
            if(k&KEY_A) {
                if(selected==0) enemyHp-=team[0].power+5;
                if(selected==1) enemyHp-=team[0].power+2;
                if(selected==2 && spheres>0) {
                    spheres--;
                    if(enemyHp<=25) { captured=1; if(teamCount<3){team[teamCount++]=(Creature){enemyNames[battleTurn%3],40,40,9,2};} mode=MODE_CITY; }
                    else team[0].hp-=7;
                } else if(selected==3) mode=MODE_CITY;
                if(enemyHp<=0) { coins+=25; mode=MODE_CITY; }
                else if(mode==MODE_BATTLE && selected!=3 && selected!=2) team[0].hp-=6;
                if(team[0].hp<=0) { team[0].hp=team[0].maxhp; mode=MODE_CITY; }
            }
            draw_battle();
        } else if(mode==MODE_MENU) {
            if(k&(KEY_X|KEY_B)) mode=MODE_CITY;
            draw_menu();
        }
        swiWaitForVBlank();
    }
    return 0;
}
