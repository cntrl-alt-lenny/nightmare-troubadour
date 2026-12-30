#include "../game/main_shared.h"
#define FX_MUL(a, b) ((int)(((long long)(a) * (b) + 0x800LL) >> 12))

extern Main_02019a88 *func_020198c8(void);
extern int FX_Sqrt(int x);

int func_02018ba0(void) {
    Main_02019a88 *work = func_020198c8();
    int dy = work->unk4a8 - work->unk4a0;
    int dx = work->unk4a4 - work->unk49c;

    return FX_Sqrt(FX_MUL(dx, dx) + FX_MUL(dy, dy));
}
