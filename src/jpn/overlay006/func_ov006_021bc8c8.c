#include "../game/ov006_shared.h"
#include "../game/scene2d.h"

extern struct SoundEntry *func_0202d528(int sound, int slot, int value, int flags);

typedef unsigned int u32;

struct SoundEntry;

extern int func_ov006_021bc588(Ov006_021c03f4 *self, int arg1);

int func_ov006_021bc8c8(Ov006_021c03f4 *self) {
    int x;

    switch (self->unk4) {
    case 2:
        x = (30 - self->unk8) * 0x100 / 30;
        break;
    case 4:
        x = self->unk8 * 0x100 / 30;
        break;
    default:
        x = 0;
        break;
    }
    REG_BG3OFS = (-(x + 0x20) & 0x1ff) | 0x1f00000;
    if (self->unk4 == 3 && self->unk10 != 0 && self->unk14 != 0) {
        self->unk14 = 0;
        func_0202d528(0x35, -1, 0, 1);
        func_ov006_021bc588(self, 1);
    }
    return 1;
}
