#include <stdio.h>
#include <unistd.h>

// Minimal native Orbis entry point used to validate the OpenOrbis link/SELF pipeline.
// This is a boot probe, not the GTS2 game.
int main() {
    printf("GTS2 PS4 native boot probe\n");
    for (;;) {
        usleep(1000000);
    }
    return 0;
}
