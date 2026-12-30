#include "../game/ov000_story.h"

typedef struct {
    char pad0[4];
    int unk4;
    int unk8;
} Ov000Unk;

extern void func_ov000_021bf8e4(Portrait *portrait, int person, int arg2);

int func_ov000_021c07b0(Ov000Unk *self) {
    func_ov000_021bf8e4(&data_ov000_02271f14[self->unk4], self->unk8, 0x200);
    return 1;
}
