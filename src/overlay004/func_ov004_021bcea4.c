#include "game/ov004_shared.h"

struct SoundEntry;

extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);
extern int func_020202fc(int index, int value);
extern int func_ov004_021bccfc(Ov004_021bb7d0 *self);
extern int func_ov004_021bc80c(Ov004_021bb7d0 *self);
extern int func_ov004_021bbe64(Ov004_021bb7d0 *self);
extern int func_ov004_021bc284(Ov004_021bb7d0 *self);
extern int func_ov004_021bc0e0(Ov004_021bb7d0 *self);
extern int func_ov004_021bba14(Ov004_021bb7d0 *self);
extern int func_ov004_021bbf90(Ov004_021bb7d0 *self);

int func_ov004_021bcea4(Ov004_021bb7d0 *self) {
    int flags = Script_GetSharedValue(0);
    int linked;

    switch (self->unk4) {
    case 0:
        if (self->unk8 == 3) {
            func_ov004_021bccfc(self);
            self->unk4 = 1;
            self->unk8 = 0;
        }
        break;
    case 1:
        func_ov004_021bc80c(self);
        if (self->unk2C != 0) {
            self->unk4 = 6;
            self->unk8 = 0;
        } else if (self->unk28 != 0) {
            self->unk4 = 2;
            self->unk8 = 0;
        }
        break;
    case 2:
        if (self->unk8 == 0x36) {
            Sound_PlayEffect(0x69, -1, 0, 1);
        }
        if (flags & 8) {
            if (self->unk8 == 0x87) {
                Sound_PlayEffect(0x5f, -1, 0, 1);
            }
        } else if (self->unk8 == 0xff) {
            if (flags & 2) {
                Sound_PlayEffect(0x5e, -1, 0, 1);
            } else {
                Sound_PlayEffect(0x5f, -1, 0, 1);
            }
        }
        linked = flags & 0x100;
        if (linked == 0 && (flags & 2)) {
            if (self->unk8 == 0x126) {
                Sound_PlayEffect(0x33, -1, 0, 1);
            }
            if (self->unk8 == 0x195) {
                Sound_PlayEffect(0x35, -1, 0, 1);
            }
        }
        if (flags & 0x40) {
            if (linked != 0 && (flags & 0x200)) {
                func_020202fc(0, flags | 0x800);
                func_ov004_021bbe64(self);
                self->unk4 = 4;
                self->unk8 = 0;
            } else if (linked != 0 && (flags & 0x400)) {
                self->unk4 = 5;
                self->unk8 = 0;
            } else {
                func_ov004_021bc284(self);
                self->unk4 = 3;
                self->unk8 = 0;
            }
        }
        break;
    case 3:
        func_ov004_021bc0e0(self);
        if (self->unk2C != 0) {
            self->unk4 = 6;
            self->unk8 = 0;
        }
        break;
    case 4:
        func_ov004_021bba14(self);
        if (self->unk2C != 0) {
            self->unk4 = 6;
            self->unk8 = 0;
        }
        break;
    case 5:
        if (self->unk8 >= 0x3c) {
            func_020202fc(0, flags | 0x2000);
            self->unk4 = 6;
            self->unk8 = 0;
        }
        break;
    case 6:
        return 0;
    }
    func_ov004_021bbf90(self);
    self->unk8++;
    return 1;
}
