#include <nds.h>
#include <stdio.h>

typedef enum { INTRO, TOWN, SHOP, WARDROBE, BATTLE } Scene;

static Scene scene = INTRO;
static int choice = 0;
static int coins = 120;
static int balls = 5;
static int x = 12, y = 8;
static int hp = 60, enemy_hp = 34;
static int outfit = 0;
static const char *names[] = {"Brillu", "Ignix", "Idrolix"};
static const char *types[] = {"ERBA", "FUOCO", "ACQUA"};
static const char *outfits[] = {"Viandante", "Bosco", "Aurora"};
static int starter = 0;

static void title(const char *page) {
    consoleClear();
    iprintf("\x1b[2;3HAPHRODITE");
    iprintf("\x1b[3;1HIL SEGRETO DELLE ORIGINI");
    iprintf("\x1b[5;1H--------------------------------");
    iprintf("\x1b[7;1H%s", page);
}

static void draw(void) {
    if (scene == INTRO) {
        title("SCEGLI IL COMPAGNO");
        iprintf("\x1b[10;3H%s %s", choice == 0 ? ">" : " ", names[0]);
        iprintf("\x1b[12;3H%s %s", choice == 1 ? ">" : " ", names[1]);
        iprintf("\x1b[14;3H%s %s", choice == 2 ? ">" : " ", names[2]);
        iprintf("\x1b[18;1HSU/GIU: scegli   A: conferma");
    } else if (scene == TOWN) {
        title("AURALIA - CITTA' CENTRALE");
        iprintf("\x1b[8;1HMonete %d   Sfere %d", coins, balls);
        iprintf("\x1b[9;1HCompagno: %s  HP %d/60", names[starter], hp);
        iprintf("\x1b[11;1H##################");
        iprintf("\x1b[12;1H#....B......S....#");
        iprintf("\x1b[13;1H#................#");
        iprintf("\x1b[14;1H#..####....####..#");
        iprintf("\x1b[15;1H#..#..#....#..#..#");
        iprintf("\x1b[16;1H#..####....####..#");
        iprintf("\x1b[17;1H#.......A........#");
        iprintf("\x1b[18;1H##################");
        iprintf("\x1b[20;1HPosizione %d,%d  Abito: %s", x, y, outfits[outfit]);
        iprintf("\x1b[22;1HPAD muovi  A interagisci  X squadra");
    } else if (scene == SHOP) {
        title("EMPORIO DELLE SFERE");
        iprintf("\x1b[10;2H%s 5 sfere - 80 monete", choice == 0 ? ">" : " ");
        iprintf("\x1b[12;2H%s Cura squadra - 30 monete", choice == 1 ? ">" : " ");
        iprintf("\x1b[14;2H%s Esci", choice == 2 ? ">" : " ");
        iprintf("\x1b[18;1HMonete: %d  Sfere: %d", coins, balls);
        iprintf("\x1b[20;1HA conferma  B indietro");
    } else if (scene == WARDROBE) {
        title("ATELIER AURORA");
        iprintf("\x1b[10;2H%s Viandante - gratis", choice == 0 ? ">" : " ");
        iprintf("\x1b[12;2H%s Bosco - 40 monete", choice == 1 ? ">" : " ");
        iprintf("\x1b[14;2H%s Aurora - 60 monete", choice == 2 ? ">" : " ");
        iprintf("\x1b[18;1HAbito attuale: %s", outfits[outfit]);
        iprintf("\x1b[20;1HA indossa  B indietro");
    } else {
        title("INCONTRO SELVATICO");
        iprintf("\x1b[9;1HCreatura selvatica  HP: %d/34", enemy_hp);
        iprintf("\x1b[11;1H%s  HP: %d/60", names[starter], hp);
        iprintf("\x1b[14;2H%s Attacca", choice == 0 ? ">" : " ");
        iprintf("\x1b[16;2H%s Usa sfera (%d)", choice == 1 ? ">" : " ", balls);
        iprintf("\x1b[18;2H%s Fuggi", choice == 2 ? ">" : " ");
        iprintf("\x1b[21;1HA conferma  B indietro");
    }
}

int main(void) {
    // Initialise the main DS display using libnds' standard text-console setup.
    consoleDemoInit();
    consoleSelect(NULL);
    iprintf("\x1b[2J");
    iprintf("\x1b[8;5HAPHRODITE");
    iprintf("\x1b[10;2HAvvio in corso...");

    while (pmMainLoop()) {
        scanKeys();
        int down = keysDown();

        if (scene == INTRO) {
            if (down & KEY_UP) choice = (choice + 2) % 3;
            if (down & KEY_DOWN) choice = (choice + 1) % 3;
            if (down & KEY_A) { starter = choice; scene = TOWN; choice = 0; }
        } else if (scene == TOWN) {
            if ((down & KEY_UP) && y > 0) --y;
            if ((down & KEY_DOWN) && y < 15) ++y;
            if ((down & KEY_LEFT) && x > 0) --x;
            if ((down & KEY_RIGHT) && x < 25) ++x;
            if (down & KEY_X) scene = BATTLE;
            if (down & KEY_A) {
                if (x >= 18 && y >= 5) { scene = SHOP; choice = 0; }
                else if (x >= 8 && x <= 16 && y >= 6) { scene = WARDROBE; choice = outfit; }
                else if (x <= 5 && y >= 10) hp = 60;
                else { scene = BATTLE; enemy_hp = 34; choice = 0; }
            }
        } else if (scene == SHOP) {
            if (down & KEY_UP) choice = (choice + 2) % 3;
            if (down & KEY_DOWN) choice = (choice + 1) % 3;
            if (down & KEY_B) scene = TOWN;
            if (down & KEY_A) {
                if (choice == 0 && coins >= 80) { coins -= 80; balls += 5; }
                else if (choice == 1 && coins >= 30) { coins -= 30; hp = 60; }
                else if (choice == 2) scene = TOWN;
            }
        } else if (scene == WARDROBE) {
            if (down & KEY_UP) choice = (choice + 2) % 3;
            if (down & KEY_DOWN) choice = (choice + 1) % 3;
            if (down & KEY_B) scene = TOWN;
            if (down & KEY_A) {
                int cost[] = {0, 40, 60};
                if (choice == outfit || coins >= cost[choice]) {
                    if (choice != outfit) coins -= cost[choice];
                    outfit = choice;
                }
            }
        } else if (scene == BATTLE) {
            if (down & KEY_UP) choice = (choice + 2) % 3;
            if (down & KEY_DOWN) choice = (choice + 1) % 3;
            if (down & KEY_B) scene = TOWN;
            if (down & KEY_A) {
                if (choice == 0) {
                    enemy_hp -= 16;
                    if (enemy_hp <= 0) { coins += 25; scene = TOWN; }
                    else hp -= 6;
                } else if (choice == 1) {
                    if (balls > 0) { --balls; if (enemy_hp <= 18) { coins += 10; scene = TOWN; } else hp -= 5; }
                } else scene = TOWN;
                if (hp <= 0) { hp = 60; scene = TOWN; }
            }
        }

        draw();
        swiWaitForVBlank();
    }
    return 0;
}
