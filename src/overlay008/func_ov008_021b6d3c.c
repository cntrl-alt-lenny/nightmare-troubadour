#include "game/memory_clear.h"

typedef unsigned int u32;
typedef struct SoundEntry SoundEntry;

typedef struct {
    char pad0[0x18];
} Struct_ov008_021b6f70;

typedef struct {
    void *unk0;
    int unk4;
    int unk8;
    char padc[4];
    int unk10;
} UnkStruct;

extern Struct_ov008_021b6f70 data_ov008_021b6f70;
extern int func_0202e214(u32 id, int frames);
extern SoundEntry *Sound_PlayEffect(u32 id, int slot, int value, int flags);

int func_ov008_021b6d3c(UnkStruct *self) {
    MI_CpuClear32(&data_ov008_021b6f70, sizeof(data_ov008_021b6f70));
    self->unk4 = 0;
    self->unk8 = 0;
    self->unk10 = -1;
    func_0202e214(0x8f00000, 0);
    Sound_PlayEffect(0x2e, -1, 0, 1);
    Sound_PlayEffect(0x2f, -1, 0, 1);
    return 1;
}
