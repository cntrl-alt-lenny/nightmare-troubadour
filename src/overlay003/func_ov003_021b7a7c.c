#include "game/memory_clear.h"

typedef struct {
    char pad0[0x64];
    char *unk64;
    int unk68;
    int unk6C;
    int unk70;
} UnkStruct;

extern char *G2_GetBG3CharPtr(void);
extern int func_ov003_021b7570(UnkStruct *self, int next);
extern int func_ov003_021b7460(UnkStruct *self, int visible);

int func_ov003_021b7a7c(UnkStruct *self, char *text) {
    self->unk64 = text;
    if (self->unk64) {
        if (!self->unk70) {
            func_ov003_021b7570(self, 0);
        }
    } else {
        MI_CpuClearFast(G2_GetBG3CharPtr() + 0x19e0, 0x2ac0);
        func_ov003_021b7460(self, 0);
    }
    return 1;
}
