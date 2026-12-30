#include "../game/shared_scene.h"

extern void *func_0202d1bc(int a, int b, int c, int d);

int func_ov000_021c0350(int *args) {
    int value = args[1];

    gSharedState.lastMusic = gSharedState.music;
    gSharedState.music = value;
    func_0202d1bc(value, 1, 0, -1);
    return 1;
}
