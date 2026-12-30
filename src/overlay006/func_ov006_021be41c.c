typedef struct Script Script;
struct SoundEntry;

typedef struct {
    Script *unk0;
    int unk4;
    int unk8;
    int unkC;
    char pad10[0x8];
    int unk18;
    char pad1C[0x8];
    int unk24;
    char pad28[0x18];
    int unk40;
    int unk44;
    int unk48;
} UnkStruct;

extern int Script_GetSharedValue(int index);
extern int func_020202fc(int index, int value);
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);
extern int func_0201edf0(Script *script);
extern int func_ov006_021be27c(UnkStruct *self);
extern int func_ov006_021be1b0(UnkStruct *self);
extern int func_ov006_021bb8a8(UnkStruct *self);
extern int func_ov006_021bb7dc(UnkStruct *self);
extern int func_ov006_021bd43c(UnkStruct *self, int arg1);
extern int func_ov006_021bd8bc(UnkStruct *self);
extern int func_ov006_021bd854(UnkStruct *self);
extern int func_ov006_021bd748(UnkStruct *self);

int func_ov006_021be41c(UnkStruct *self) {
    int flags = Script_GetSharedValue(0);

    switch (self->unk4) {
    case 0:
        if (self->unkC == 3) {
            func_ov006_021be27c(self);
            self->unk4 = 1;
            self->unkC = 0;
        }
        break;
    case 1:
        func_ov006_021be1b0(self);
        if (self->unkC == 0x3c) {
            func_020202fc(0, flags | 4);
        } else if (self->unkC >= 0x5a) {
            func_ov006_021bb8a8(self);
            func_ov006_021bb7dc(self);
            func_ov006_021bd43c(self, 1);
            func_020202fc(0, flags & ~4);
            self->unk4 = 2;
            self->unkC = 0;
        }
        break;
    case 2:
        func_ov006_021bd8bc(self);
        if (self->unk40 != 0) {
            self->unk40 = 0;
            switch (self->unk8) {
            case 0:
                Sound_PlayEffect(0x3a, -1, 0, 1);
                if (self->unk24 == 0) {
                    func_020202fc(0, flags | 2);
                    self->unk4 = 3;
                    self->unkC = 0;
                } else {
                    func_020202fc(0, flags | 1);
                    self->unk18 = 1;
                    self->unk4 = 6;
                    self->unkC = 0;
                }
                break;
            case 1:
            default:
                Sound_PlayEffect(0x42, -1, 0, 1);
                func_020202fc(0, flags | 1);
                self->unk4 = 6;
                self->unkC = 0;
                break;
            }
        }
        break;
    case 3:
        if (self->unkC == 0xa) {
            func_ov006_021bd854(self);
        }
        if (self->unkC >= 0x1e) {
            self->unk4 = 4;
            self->unkC = 0;
        }
        break;
    case 4:
        func_ov006_021bd748(self);
        if (self->unk40 != 0) {
            self->unk40 = 0;
            Sound_PlayEffect(0x42, -1, 0, 1);
            func_020202fc(0, flags & ~2);
            self->unk4 = 5;
            self->unkC = 0;
        }
        break;
    case 5:
        if (self->unkC >= 0x1e) {
            func_ov006_021bd43c(self, 0);
            self->unk4 = 2;
            self->unkC = 0;
        }
        break;
    case 6:
        if (func_0201edf0(self->unk0) == 0) {
            self->unk0 = 0;
            self->unk4 = 7;
            self->unkC = 0;
        }
        break;
    case 7:
        return 0;
    }
    self->unkC++;
    return 1;
}
