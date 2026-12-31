// APHRODITE - minimal BlocksDS startup diagnostic
#include <nds.h>
#include <stdio.h>

int main(void)
{
    // Use the standard libnds text console on the sub screen.
    consoleDemoInit();

    iprintf("\x1b[2J");
    iprintf("\x1b[5;8HAPHRODITE");
    iprintf("\x1b[8;3HTEST DI AVVIO");
    iprintf("\x1b[11;2HBlocksDS / ARM9");
    iprintf("\x1b[15;2HSe leggi questo testo,");
    iprintf("\x1b[16;2Hla ROM e' partita.");
    iprintf("\x1b[21;2HPREM I START PER USCIRE");

    while (1)
    {
        swiWaitForVBlank();
        scanKeys();
        if (keysDown() & KEY_START)
            break;
    }

    return 0;
}
