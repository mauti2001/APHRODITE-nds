#include <nds.h>
#include <stdio.h>
#include <string.h>

typedef enum { MODE_INTRO, MODE_CITY, MODE_BATTLE, MODE_MENU, MODE_SHOP, MODE_OUTFITS } Mode;
typedef struct { const char *name; int hp, maxhp, power, type; } Creature;

static Mode mode = MODE_INTRO;
static int px = 12, py = 9, coins = 120, spheres = 5, teamCount = 1;
static int starter = 0, selected = 0, enemyHp = 34, enemyIndex = 0;
static int outfit = 0;
static Creature team[3];
static const char *starterNames[3] = {"Brillu", "Ignix", "Idrolix"};
static const char *typeNames[3] = {"ERBA", "FUOCO", "ACQUA"};
static const char *enemyNames[3] = {"Muschio", "Flaria", "Rivolo"};
static const char *outfitNames[3] = {"Viandante", "Bosco", "Aurora"};
static const char *statusMessage = "Benvenuto ad Auralia!";

static void header(const char *sub) {
    consoleClear();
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
    for (int i = 0; i < 3; i++)
        iprintf("%s %-9s [%s]\n", selected == i ? ">" : " ", starterNames[i], typeNames[i]);
    iprintf("\nSU/GIU: scegli   A: conferma\n");
}

static void draw_city(void) {
    static const char *baseMap[8] = {
        "##################",
        "#....B...........#",
        "#................#",
        "#..####....####..#",
        "#..#..#....#..#..#",
        "#..####....####..#",
        "#......F.........#",
        "##################"
    };
    char row[19];
    int mx = 1 + (px * 16) / 28;
    int my = 1 + (py * 6) / 18;

    header("AURALIA - CITTA' CENTRALE");
    iprintf("Monete:%d  Sfere:%d  Abito:%s\n", coins, spheres, outfitNames[outfit]);
    iprintf("%s  HP %d/%d\n\n", team[0].name, team[0].hp, team[0].maxhp);
    for (int y = 0; y < 8; y++) {
        memcpy(row, baseMap[y], 19);
        if (y == 1) row[14] = 'S';
        if (y == 4) row[3] = 'C';
        if (y == 5) row[12] = 'A';
        if (y == my && mx > 0 && mx < 17) row[mx] = '@';
        row[18] = '\0';
        iprintf("%s\n", row);
    }
    iprintf("\nB Bosco  S Sfere  A Atelier  C Centro\n");
    iprintf("Posizione: %d,%d\n", px, py);
    iprintf("PAD: muovi  A: interagisci  X: squadra\n");
    iprintf("%s\n", statusMessage);
}

static void draw_battle(void) {
    header("INCONTRO SELVATICO");
    iprintf("AVVERSARIO: %s [%s]\n", enemyNames[enemyIndex], typeNames[(enemyIndex + 1) % 3]);
    iprintf("HP nemico: %d/34\n\n", enemyHp);
    iprintf("%s [%s]  HP: %d/%d\n\n", team[0].name, typeNames[team[0].type], team[0].hp, team[0].maxhp);
    iprintf("%s Attacco speciale\n", selected == 0 ? ">" : " ");
    iprintf("%s Mossa rapida\n", selected == 1 ? ">" : " ");
    iprintf("%s Usa sfera (%d)\n", selected == 2 ? ">" : " ", spheres);
    iprintf("%s Fuggi\n", selected == 3 ? ">" : " ");
    iprintf("\nSU/GIU: scegli   A: esegui\n");
    iprintf("%s\n", statusMessage);
}

static void draw_menu(void) {
    header("DIARIO / SQUADRA");
    iprintf("Allenatore di Auralia\n");
    iprintf("Monete: %d   Sfere: %d\n\n", coins, spheres);
    iprintf("SQUADRA\n");
    for (int i = 0; i < teamCount; i++)
        iprintf("- %-9s %-5s HP %d/%d\n", team[i].name, typeNames[team[i].type], team[i].hp, team[i].maxhp);
    iprintf("\nAbito: %s\n", outfitNames[outfit]);
    iprintf("B o X: torna alla citta'\n");
}

static void draw_shop(void) {
    header("EMPORIO DELLE SFERE");
    iprintf("Monete disponibili: %d\n\n", coins);
    iprintf("%s Pacco da 5 sfere - 80 monete\n", selected == 0 ? ">" : " ");
    iprintf("%s Cura squadra - 30 monete\n", selected == 1 ? ">" : " ");
    iprintf("%s Esci dal negozio\n", selected == 2 ? ">" : " ");
    iprintf("\nSU/GIU: scegli  A: conferma  B: esci\n");
}

static void draw_outfits(void) {
    header("ATELIER AURORA");
    iprintf("Scegli il tuo abito da viaggio:\n\n");
    iprintf("%s Viandante - gratuito\n", selected == 0 ? ">" : " ");
    iprintf("%s Bosco - 40 monete\n", selected == 1 ? ">" : " ");
    iprintf("%s Aurora - 60 monete\n", selected == 2 ? ">" : " ");
    iprintf("\nAbito attuale: %s\n", outfitNames[outfit]);
    iprintf("SU/GIU: scegli  A: indossa  B: esci\n");
}

static void start_battle(void) {
    mode = MODE_BATTLE;
    selected = 0;
    enemyHp = 34;
    statusMessage = "Una creatura selvatica ti blocca il cammino!";
}

int main(void) {
    // Initialize both Nintendo DS screens explicitly.
    videoSetMode(MODE_0_2D);
    videoSetModeSub(MODE_0_2D);
    vramSetBankA(VRAM_A_MAIN_BG);
    vramSetBankC(VRAM_C_SUB_BG);

    PrintConsole *topConsole = consoleInit(
        NULL, 0, BgType_Text4bpp, BgSize_T_256x256, 31, 0, true, true
    );
    PrintConsole *bottomConsole = consoleInit(
        NULL, 0, BgType_Text4bpp, BgSize_T_256x256, 31, 0, false, true
    );

    consoleSelect(topConsole);
    consoleClear();
    iprintf("APHRODITE\\n");
    iprintf("IL SEGRETO DELLE ORIGINI\\n");
    iprintf("Avvio in corso...\\n");

    consoleSelect(bottomConsole);
    consoleClear();
    iprintf("APHRODITE - SCHERMO INFERIORE\\n");
    iprintf("Se leggi questo messaggio,\\n");
    iprintf("il motore grafico e' attivo.\\n");

    consoleSelect(topConsole);

    while (1) {
        scanKeys();
        int k = keysDown();

        if (mode == MODE_INTRO) {
            if (k & KEY_UP) selected = (selected + 2) % 3;
            if (k & KEY_DOWN) selected = (selected + 1) % 3;
            if (k & KEY_A) {
                starter = selected;
                team[0] = (Creature){starterNames[starter], 60, 60, 14, starter};
                mode = MODE_CITY;
                selected = 0;
                statusMessage = "Esplora la citta' e visita i negozi.";
            }
            draw_intro();
        } else if (mode == MODE_CITY) {
            if ((k & KEY_UP) && py > 0) py--;
            if ((k & KEY_DOWN) && py < 18) py++;
            if ((k & KEY_LEFT) && px > 0) px--;
            if ((k & KEY_RIGHT) && px < 28) px++;
            if (k & KEY_X) mode = MODE_MENU;
            if (k & KEY_A) {
                if (py <= 3) {
                    enemyIndex = (enemyIndex + 1) % 3;
                    start_battle();
                } else if (px >= 20 && py >= 7 && py <= 11) {
                    mode = MODE_SHOP;
                    selected = 0;
                } else if (px <= 5 && py >= 12) {
                    team[0].hp = team[0].maxhp;
                    statusMessage = "La tua squadra e' stata curata!";
                } else if (px >= 10 && px <= 18 && py >= 5 && py <= 7) {
                    mode = MODE_OUTFITS;
                    selected = 0;
                } else {
                    statusMessage = "Avvicinati a un edificio per interagire.";
                }
            }
            draw_city();
        } else if (mode == MODE_BATTLE) {
            if (k & KEY_UP) selected = (selected + 3) % 4;
            if (k & KEY_DOWN) selected = (selected + 1) % 4;
            if (k & KEY_A) {
                if (selected == 3) {
                    mode = MODE_CITY;
                    statusMessage = "Sei tornato ad Auralia.";
                } else if (selected == 2) {
                    if (spheres <= 0) {
                        statusMessage = "Non hai sfere! Visita l'emporio.";
                    } else {
                        spheres--;
                        if (enemyHp <= 25 && teamCount < 3) {
                            team[teamCount++] = (Creature){enemyNames[enemyIndex], 40, 40, 9, (enemyIndex + 1) % 3};
                            coins += 10;
                            mode = MODE_CITY;
                            statusMessage = "Cattura riuscita! Nuova creatura in squadra.";
                        } else {
                            team[0].hp -= 7;
                            statusMessage = "La creatura si libera! Riprova dopo averla indebolita.";
                        }
                    }
                } else {
                    enemyHp -= team[0].power + (selected == 0 ? 5 : 2);
                    if (enemyHp <= 0) {
                        coins += 25;
                        mode = MODE_CITY;
                        statusMessage = "Vittoria! Hai guadagnato 25 monete.";
                    } else {
                        team[0].hp -= 6;
                        statusMessage = "La creatura selvatica contrattacca!";
                    }
                }
                if (team[0].hp <= 0) {
                    team[0].hp = team[0].maxhp;
                    mode = MODE_CITY;
                    statusMessage = "La squadra e' stata riportata al Centro Creature.";
                }
            }
            draw_battle();
        } else if (mode == MODE_MENU) {
            if (k & (KEY_X | KEY_B)) mode = MODE_CITY;
            draw_menu();
        } else if (mode == MODE_SHOP) {
            if (k & KEY_UP) selected = (selected + 2) % 3;
            if (k & KEY_DOWN) selected = (selected + 1) % 3;
            if (k & KEY_B) mode = MODE_CITY;
            if (k & KEY_A) {
                if (selected == 0) {
                    if (coins >= 80) { coins -= 80; spheres += 5; statusMessage = "Hai acquistato 5 sfere."; }
                    else statusMessage = "Monete insufficienti.";
                } else if (selected == 1) {
                    if (coins >= 30) { coins -= 30; team[0].hp = team[0].maxhp; statusMessage = "Squadra curata!"; }
                    else statusMessage = "Monete insufficienti.";
                } else mode = MODE_CITY;
            }
            draw_shop();
        } else if (mode == MODE_OUTFITS) {
            if (k & KEY_UP) selected = (selected + 2) % 3;
            if (k & KEY_DOWN) selected = (selected + 1) % 3;
            if (k & KEY_B) mode = MODE_CITY;
            if (k & KEY_A) {
                int price[3] = {0, 40, 60};
                if (selected == outfit || coins >= price[selected]) {
                    coins -= (selected == outfit) ? 0 : price[selected];
                    outfit = selected;
                    statusMessage = "Nuovo abito indossato!";
                } else statusMessage = "Monete insufficienti.";
            }
            draw_outfits();
        }

        swiWaitForVBlank();
    }
    return 0;
}
