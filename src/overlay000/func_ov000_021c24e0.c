#include "game/shared_scene.h"

extern void func_0202d7fc(int a, int b, int c, int d);

int func_ov000_021c24e0(int *args) {
    int value = args[1];

    gSharedState.unkb68 = gSharedState.mode;
    gSharedState.mode = value;
    func_0202d7fc(value, 1, 0, -1);
    return 1;
}
