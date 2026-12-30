#include "../game/save.h"
#include "../game/ov005_shared.h"

extern u32 data_020961ec[];
extern int func_020272d8(int cardId);
extern void func_02027348(int arg0, int arg1);

int func_ov005_021b9d88(Ov005_021c087c *self) {
    int won[4];
    int lost[4];
    int index;
    int mask;
    int value;
    int shift;
    int i;
    int points;

    for (i = 0; i < 4; i++) {
        won[i] = 0;
        lost[i] = 0;
    }
    won[0] = 1;
    won[self->unk1d0] = 1;
    for (i = 0; i < 5; i++) {
        index = i == 4 ? self->unk1d0 : 0;
        if (func_020272d8(self->unk1b4[i]) == 0) {
            won[index] = 0;
            lost[index] = 1;
        }
    }
    for (i = 0, shift = 0; i < 4; i++, shift += 8) {
        mask = 0xff << shift;
        value = (gSave.unkc04[self->unkb4[self->unk1ac]] & mask) >> shift;
        if (won[i]) {
            value++;
            if (value >= 0x100) {
                value = 0xff;
            }
        } else if (lost[i]) {
            value = 0;
        }
        gSave.unkc04[self->unkb4[self->unk1ac]] &= ~mask;
        gSave.unkc04[self->unkb4[self->unk1ac]] |= value << shift;
    }
    for (i = 0; i < 5; i++) {
        func_02027348(self->unk1b4[i], 1);
    }
    points = gSave.points - 0x96;
    if (points < 0) {
        points = 0;
    }
    gSave.points = points;
    data_020961ec[self->unkb4[self->unk1ac]] |= 1 << self->unk1b0;
    gSave.unkc54 |= 1 << self->unkb4[self->unk1ac];
    return 1;
}
