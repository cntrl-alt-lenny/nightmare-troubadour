#include "../game/main_shared.h"
#define FX_MUL(a, b) ((int)(((long long)(a) * (b) + 0x800LL) >> 12))

extern Main_02019a88 *func_02019880(void);
extern int FX_Sqrt(int x);

int func_02018b58(void) {
    Main_02019a88 *work = func_02019880();
    int dy = work->unk4a8 - work->unk4a0;
    int dx = work->unk4a4 - work->unk49c;

    return FX_Sqrt(FX_MUL(dx, dx) + FX_MUL(dy, dy));
}
