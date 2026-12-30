typedef unsigned short u16;

typedef struct {
    char pad0[0x44];
    u16 unk44;
} Unk02094c60;

typedef struct {
    char pad0[0xc];
    int unkc;
    int unk10;
} Unk021b66ac;

struct SoundEntry;

extern Unk02094c60 data_02094c60;

extern int Script_GetSharedValue(int index);
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);
extern void func_020202fc(int, int);

int func_ov009_021b66ac(Unk021b66ac *self) {
    int keys = data_02094c60.unk44;
    int value = Script_GetSharedValue(0);

    if (self->unkc == 0 && !(value & 1)) {
        if (keys & 8) {
            Sound_PlayEffect(0x3a, -1, 0, 1);
            self->unk10 = 0;
            func_020202fc(0, value | 1);
        } else if (keys & 2) {
            Sound_PlayEffect(0x42, -1, 0, 1);
            self->unk10 = 1;
            func_020202fc(0, value | 1);
        }
    }
    if (self->unkc > 0) {
        self->unkc--;
    }
    return 1;
}
