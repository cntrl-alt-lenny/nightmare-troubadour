#include "../game/ov000_story.h"

typedef struct {
    char pad0[4];
    int unk4;
    int unk8;
} Ov000Unk;

extern void func_ov000_021bf9e0(Portrait *portrait, int person, int arg2);

int func_ov000_021c08ac(Ov000Unk *self) {
    func_ov000_021bf9e0(&data_ov000_022740f4[self->unk4], self->unk8, 0x200);
    return 1;
}
