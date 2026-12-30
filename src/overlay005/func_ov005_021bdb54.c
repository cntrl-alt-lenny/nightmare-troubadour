typedef struct UnkStruct {
    char pad0[4];
    int unk4;
    int unk8;
    int unkC;
    char pad10[0xf4];
    int unk104[41];
    int unk1a8;
    int unk1ac;
    int unk1b0;
    char pad1b4[0x1c];
    int unk1d0;
    int unk1d4;
    char pad1d8[4];
    int unk1dc;
    char pad1e0[4];
    int unk1e4;
    char pad1e8[4];
    int unk1ec;
    char pad1f0[0xc];
    int unk1fc;
    int unk200;
    int unk204;
} UnkStruct;

typedef struct {
    char pad0[8];
    char unk8[0x18];
} UnkEntry;

struct SoundEntry;

extern char data_ov005_021c0ef4[];
extern UnkEntry data_ov005_021c0b6c[];
extern char data_ov005_021c0dec[];
extern char data_ov005_021c0608[];
extern char data_ov005_021c0a94[];
extern int data_ov003_021bb378;

extern int Script_GetSharedValue(int index);
extern int func_020202fc(int, int);
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);
extern int sprintf(char *dst, const char *fmt, ...);
extern int func_ov005_021bd700(UnkStruct *self);
extern int func_ov005_021bcef0(UnkStruct *self);
extern int func_ov005_021bfd54(void *self, int arg1, int arg2);
extern int func_ov005_021bccc0(UnkStruct *self);
extern int func_ov005_021bc740(UnkStruct *self);
extern int func_ov005_021bb7d8(UnkStruct *self);
extern int func_ov005_021bc688(UnkStruct *self);
extern int func_ov005_021bc1e0(UnkStruct *self);
extern int func_ov005_021beffc(void *holder, int row);
extern int func_ov005_021bc030(UnkStruct *self);
extern int func_ov003_021b8f04(void *self);
extern int func_ov003_021b8e4c(void *self);

int func_ov005_021bdb54(UnkStruct *self) {
    int flags = Script_GetSharedValue(0);

    switch (self->unk4) {
    case 0:
        if (self->unkC == 3) {
            self->unk1ac = self->unk1ec + self->unk1d4;
            func_ov005_021bd700(self);
            self->unk1fc = 30;
            self->unk4 = 1;
            self->unkC = 0;
        }
        break;
    case 1:
        func_ov005_021bcef0(self);
        if (self->unkC == 3) {
            flags |= 4;
            func_020202fc(0, flags);
            func_ov005_021bfd54(data_ov005_021c0ef4, self->unk104[self->unk1ac], 0);
        }
        if (self->unk200 != 0) {
            self->unk200 = 0;
            switch (self->unk8) {
            case 0:
                Sound_PlayEffect(0x4a, -1, 0, 1);
                func_020202fc(0, flags | 1);
                self->unk1ac = self->unk1ec + self->unk1d4;
                func_020202fc(2, self->unk1ac);
                sprintf(data_ov005_021c0dec, data_ov005_021c0608, data_ov005_021c0b6c[self->unk1ac].unk8);
                self->unk1a8 = 10;
                func_ov005_021bccc0(self);
                self->unk1fc = 30;
                self->unk4 = 2;
                self->unkC = 0;
                break;
            case 1:
            default:
                Sound_PlayEffect(0x42, -1, 0, 1);
                func_020202fc(0, flags | 0x10);
                self->unk4 = 4;
                self->unkC = 0;
                break;
            }
        }
        break;
    case 2:
        func_ov005_021bc740(self);
        if (self->unk200 != 0) {
            self->unk200 = 0;
            switch (self->unk8) {
            case 0:
                Sound_PlayEffect(0x3a, -1, 0, 1);
                func_020202fc(0, (flags | 2) & ~4);
                self->unk1b0 = self->unk1dc;
                func_020202fc(3, self->unk1b0);
                func_ov005_021bb7d8(self);
                func_020202fc(4, self->unk1d0);
                func_ov005_021bc688(self);
                self->unk4 = 3;
                self->unkC = 0;
                break;
            case 1:
            default:
                Sound_PlayEffect(0x42, -1, 0, 1);
                func_020202fc(0, flags & ~1);
                func_ov005_021bd700(self);
                self->unk1fc = 30;
                self->unk4 = 1;
                self->unkC = 0;
                break;
            }
        }
        break;
    case 3:
        func_ov005_021bc1e0(self);
        if (self->unkC == 0x249) {
            func_ov005_021beffc(data_ov005_021c0a94, self->unk1e4);
        } else if (self->unkC == (self->unk1d0 == 3 ? 0x294 : 0x258)) {
            flags |= 8;
            func_020202fc(0, flags);
            self->unk1fc = 45;
        }
        if (self->unk200 != 0) {
            self->unk200 = 0;
            Sound_PlayEffect(0x42, -1, 0, 1);
            func_020202fc(0, flags & ~0xb);
            func_ov005_021bc030(self);
            func_ov005_021bd700(self);
            self->unk1fc = 30;
            self->unk4 = 1;
            self->unkC = 0;
        }
        break;
    case 4:
        return 0;
    }

    func_020202fc(5, self->unk4);
    if (self->unk204 != 0 && self->unk4 >= 1 && self->unkC != 0) {
        func_ov003_021b8f04(&data_ov003_021bb378);
        func_ov003_021b8e4c(&data_ov003_021bb378);
    }
    self->unkC++;
    return 1;
}
