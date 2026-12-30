typedef unsigned int u32;

typedef struct {
    char pad0[4];
    int unk4;
    int unk8;
    char padC[4];
    int unk10;
    int unk14;
} UnkStruct;

struct SoundEntry;

#define REG_BG3OFS (*(volatile u32 *)0x0400001c)

extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);
extern int func_ov006_021be8b4(UnkStruct *self, int arg1);

int func_ov006_021bebf8(UnkStruct *self) {
    int x;

    switch (self->unk4) {
    case 2:
        x = (30 - self->unk8) * 0x100 / 30;
        break;
    case 4:
        x = self->unk8 * 0x100 / 30;
        break;
    default:
        x = 0;
        break;
    }
    REG_BG3OFS = (-(x + 0x20) & 0x1ff) | 0x1f00000;
    if (self->unk4 == 3 && self->unk10 != 0 && self->unk14 != 0) {
        self->unk14 = 0;
        Sound_PlayEffect(0x35, -1, 0, 1);
        func_ov006_021be8b4(self, 1);
    }
    return 1;
}
