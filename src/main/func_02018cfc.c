#include "game/main_shared.h"
#define FX_MUL(a, b) ((int)(((long long)(a) * (b) + 0x800LL) >> 12))

extern Main_02019a88 *func_02019a88(void);
extern int FX_Sqrt(int x);

int func_02018cfc(int x, int y) {
    Main_02019a88 *work = func_02019a88();
    int dy = y - work->unk4a0;
    int dx = x - work->unk49c;

    return FX_Sqrt(FX_MUL(dx, dx) + FX_MUL(dy, dy));
}
