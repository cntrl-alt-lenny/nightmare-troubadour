#include "game/memory_clear.h"

typedef struct {
    int unk0;
    int unk4;
    int unk8;
    int unkc;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
} Struct_ov003_021b97a0;

typedef struct {
    void *script;
    int state;
    int timer;
} ScriptHolder;

extern ScriptHolder data_ov003_021bb3a8;

int func_ov003_021b97a0(Struct_ov003_021b97a0 *self) {
    MI_CpuClear32(&data_ov003_021bb3a8, 0x20);
    self->unk4 = 0;
    self->unk8 = 0;
    self->unkc = 0;
    self->unk10 = 0;
    self->unk14 = 0;
    self->unk18 = 0;
    self->unk1c = 0;
    return 1;
}
