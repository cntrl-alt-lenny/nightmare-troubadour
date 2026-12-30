#include "../game/shared_scene.h"

extern void *func_0202d1fc(int a, int b, int c, int d);

int func_ov000_021c044c(int *args) {
    int value = args[1];

    gSharedState.lastMusic = gSharedState.music;
    gSharedState.music = value;
    func_0202d1fc(value, 1, 0, -1);
    return 1;
}
