#include <nds.h>
#include <stdio.h>

static volatile unsigned int frames = 0;

static void onVBlank(void) {
    frames++;
}

int main(void) {
    irqSet(IRQ_VBLANK, onVBlank);
    consoleDemoInit();

    iprintf("APHRODITE - TEST AVVIO\n");
    iprintf("Esempio basato su hello_world\n");
    iprintf("devkitPro / libnds / Calico\n");
    iprintf("\nSe compare questo testo, ARM9\n");
    iprintf("e la console video sono attivi.\n");
    iprintf("\nPremi START per uscire.\n");

    while (pmMainLoop()) {
        swiWaitForVBlank();
        scanKeys();
        if (keysDown() & KEY_START) {
            iprintf("\nSTART rilevato.\n");
            break;
        }
        iprintf("\x1b[18;0HFrame: %u   ", frames);
    }

    return 0;
}
