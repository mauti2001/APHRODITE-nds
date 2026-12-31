#include <nds.h>
#include <stdint.h>

int main(void) {
    /*
     * APHRODITE boot diagnostic:
     * bypass libnds text consoles and draw directly to the main LCD.
     * A visible colour pattern proves ARM9 reached main().
     *
     * Current libnds/Calico startup does not declare irqInit(); this
     * diagnostic does not need to install or enable an IRQ handler.
     */
    videoSetMode(MODE_FB0);
    vramSetBankA(VRAM_A_LCD);

    volatile uint16_t *framebuffer = (volatile uint16_t *)0x06000000;
    for (int y = 0; y < 192; y++) {
        for (int x = 0; x < 256; x++) {
            uint16_t color;
            if (x < 64) {
                color = RGB15(31, 0, 0);
            } else if (x < 128) {
                color = RGB15(0, 31, 0);
            } else if (x < 192) {
                color = RGB15(0, 0, 31);
            } else {
                color = RGB15(31, 31, 31);
            }
            framebuffer[y * 256 + x] = color;
        }
    }

    while (1) {
        swiWaitForVBlank();
    }

    return 0;
}
