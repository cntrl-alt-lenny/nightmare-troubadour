#include "game/ov003_shared.h"
#include "game/ov010_shared.h"

struct SoundEntry;

typedef struct {
    Script *script;
    void *unk4;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int unk20;
    char pad24[8];
    int unk2C;
    int unk30;
    char pad34[8];
    int unk3C;
    char pad40[8];
    int unk48;
    char pad4C[0x264];
    int *unk2B0;
    int unk2B4;
} Struct_ov010_021bfc3c;

extern Ov003_021b8e4c data_ov003_021bb378;

extern int func_020202fc(int index, int value);
extern int func_020274a4(int id);
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);
extern int func_ov003_021b8e4c(Ov003_021b8e4c *self);
extern int func_ov003_021b8f04(Ov003_021b8e4c *self);
extern int func_ov010_021bc00c(Ov010_021bbeb0 *self, int arg1);
extern int func_ov010_021bc0f0(Ov010_021bbeb0 *self);
extern int func_ov010_021bc238(Struct_ov010_021bfc3c *self);
extern int func_ov010_021bc364(Struct_ov010_021bfc3c *self);
extern int func_ov010_021bc5b4(Struct_ov010_021bfc3c *self);
extern int func_ov010_021bd324(Struct_ov010_021bfc3c *self);
extern int func_ov010_021bd96c(Struct_ov010_021bfc3c *self);
extern int func_ov010_021be0cc(Ov010_021bbeb0 *self);

int func_ov010_021be3b4(void *record) {
    Struct_ov010_021bfc3c *self = record;
    int flags = Script_GetSharedValue(0);

    switch (self->unk8) {
    case 0:
        if (self->unk10 == 6) {
            flags |= 1;
            func_ov010_021be0cc((Ov010_021bbeb0 *)self);
            self->unk2C = 6;
            self->unk8 = 1;
            self->unk10 = 0;
        }
        break;
    case 1:
        func_ov010_021bd96c(self);
        if (self->unk10 == 3) {
            func_ov010_021bc364(self);
            func_ov010_021bc0f0((Ov010_021bbeb0 *)self);
            flags |= 4;
        }
        if (self->unk30 != 0) {
            self->unk30 = 0;
            switch (self->unkC) {
            case 0:
                Sound_PlayEffect(0x3a, -1, 0, 1);
                flags = (flags | 2) & ~5;
                func_ov010_021bd324(self);
                self->unk2C = 6;
                self->unk8 = 2;
                self->unk10 = 0;
                break;
            case 1:
            default:
                Sound_PlayEffect(0x42, -1, 0, 1);
                self->unk8 = 3;
                self->unk10 = 0;
                flags |= 0x20;
                break;
            }
        }
        break;
    case 2:
        func_ov010_021bc5b4(self);
        if (self->unk10 == 3) {
            func_ov010_021bc238(self);
            func_ov010_021bc00c((Ov010_021bbeb0 *)self, self->unk2B4 > 0 && func_020274a4(*self->unk2B0));
            flags |= 8;
        }
        if (self->unk30 != 0) {
            self->unk30 = 0;
            Sound_PlayEffect(0x42, -1, 0, 1);
            flags = (flags | 1) & ~0xa;
            func_ov010_021be0cc((Ov010_021bbeb0 *)self);
            self->unk2C = 6;
            self->unk8 = 1;
            self->unk10 = 0;
        }
        break;
    case 3:
        return 0;
    }
    if (self->unk48 != 0) {
        flags |= 0x10;
    } else {
        flags &= ~0x10;
    }
    func_020202fc(0, flags);
    if (self->unk3C != 0 && self->unk8 >= 1 && self->unk10 != 0) {
        func_ov003_021b8f04(&data_ov003_021bb378);
        func_ov003_021b8e4c(&data_ov003_021bb378);
    }
    self->unk10++;
    return 1;
}
