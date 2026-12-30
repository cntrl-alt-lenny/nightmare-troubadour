#include "game/memory_clear.h"

typedef struct Script Script;

typedef struct {
    Script *unk0;
    char pad4[0x10];
    int unk14;
    char pad18[0x4];
    int unk1c;
    char pad20[0x50];
    int unk70;
    int unk74;
    char pad78[0x8];
    int unk80;
} Unk021bf370;

extern int G2_GetBG3CharPtr(void);
extern int func_ov010_021beeac(void *self, int value);

int func_ov010_021bf2dc(Unk021bf370 *self, int value) {
    self->unk74 = value;
    if (self->unk74 != 0) {
        func_ov010_021beeac(self, 0);
    } else {
        char *base = (char *)G2_GetBG3CharPtr() + 0x1b20;
        MI_CpuClearFast(base, 0x2ac0);
    }
    return 1;
}
