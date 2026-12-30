#include "game/ov003_shared.h"
#include "game/ov010_shared.h"
#include "game/scene2d.h"

struct SoundEntry;

extern int func_020202fc(int index, int value);
extern int func_020274a4(int cardId);
extern int func_ov010_021bc0f0(Ov010_021bbeb0 *self);
extern int func_ov010_021bc238(Ov010_021bbeb0 *self);
extern int func_ov010_021bc364(Ov010_021bbeb0 *self);
extern int func_ov010_021bd96c(Ov010_021bbeb0 *self);
extern int func_ov010_021be0cc(Ov010_021bbeb0 *self);

int func_ov010_021be3b4(void *record) {
    Ov010_021bbeb0 *self = record;
    int flags = Script_GetSharedValue(0);

    switch (self->unk8) {
    case 0:
        if (self->unk10 == 6) {
            flags |= 1;
            func_ov010_021be0cc(self);
            self->unk2C = 6;
            self->unk8 = 1;
            self->unk10 = 0;
        }
        break;
    case 1:
        func_ov010_021bd96c(self);
        if (self->unk10 == 3) {
            func_ov010_021bc364(self);
            func_ov010_021bc0f0(self);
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
            func_ov010_021bc00c(self, self->unk2B4 > 0 && func_020274a4(*self->unk2b0));
            flags |= 8;
        }
        if (self->unk30 != 0) {
            self->unk30 = 0;
            Sound_PlayEffect(0x42, -1, 0, 1);
            flags = (flags | 1) & ~0xa;
            func_ov010_021be0cc(self);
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
    if (self->unk3c != 0 && self->unk8 >= 1 && self->unk10 != 0) {
        func_ov003_021b8f04(&data_ov003_021bb378);
        func_ov003_021b8e4c(&data_ov003_021bb378);
    }
    self->unk10++;
    return 1;
}
