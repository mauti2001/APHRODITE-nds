#include <nds.h>
#include <stdio.h>

int main(void) {
    consoleDemoInit();

    iprintf("\x1b[2J");
    iprintf("\x1b[5;5HAPHRODITE");
    iprintf("\x1b[7;3HTEST AVVIO NINTENDO DS");
    iprintf("\x1b[10;2HSe leggi questo testo,");
    iprintf("\x1b[12;2Hil programma ARM9 e' partito.");
    iprintf("\x1b[16;2HPremi START per aggiornare.");

    while (1) {
        scanKeys();
        if (keysDown() & KEY_START) {
            iprintf("\x1b[20;2HSTART RILEVATO");
        }
        swiWaitForVBlank();
    }
    return 0;
}
