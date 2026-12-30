typedef short s16;

typedef struct {
    s16 id;
    s16 unk2;
} Struct_0206af70;

typedef struct {
    int unk0;
    int unk4;
} Unk_02283560;

typedef struct {
    int unk0;
    int unk4;
} Unk_02284280;

typedef struct {
    int unk0;
    int unk4;
} Unk_be4;

typedef struct {
    char pad0[0x924];
    char unk924[0x28];
    char unk94c[0x28];
    char pad974[0xbbc - 0x974];
    int unkbbc;
    unsigned int unkbc0;
    int unkbc4;
    int unkbc8;
    int unkbcc;
    char padbd0[0xbe4 - 0xbd0];
    Unk_be4 unkbe4;
    char padbec[0xc08 - 0xbec];
    int unkc08[2];
    int unkc10;
    char padc14[0xc24 - 0xc14];
    int unkc24;
} Ov020Animation;

struct SoundEntry;

extern Unk_02283560 data_ov020_02283560;
extern Unk_02284280 data_ov020_02284280[16];
extern const char data_ov020_0227f66c[];
extern const char data_ov020_0227f658[];

extern int sprintf(char *dst, const char *fmt, ...);
extern void func_ov020_022761e8(Unk_02284280 *slots, int id, int value, Unk_be4 *position, int arg4);
extern Struct_0206af70 *func_ov020_0227654c(int id);
extern void func_020202fc(int, int);
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);
extern int Script_GetSharedValue(int index);

int func_ov020_022700e0(Ov020Animation *self) {
    switch (self->unkbc8) {
    case 0:
        data_ov020_02283560.unk4 = 0;
        self->unkbc8 = 1;
        self->unkbcc = 0;
        break;
    case 1: {
        int id;
        Struct_0206af70 *entry;

        if (self->unkbcc < 60) {
            break;
        }
        if (self->unkbc4 == 0) {
            id = 0;
        } else {
            func_ov020_022761e8(data_ov020_02284280, 0x17, 0, 0, 0);
            id = self->unkbc4;
            sprintf(self->unk924, data_ov020_0227f66c, id);
            sprintf(self->unk94c, data_ov020_0227f658);
        }
        entry = func_ov020_0227654c(id);
        if (entry == 0) {
            entry = func_ov020_0227654c(0);
        }
        self->unkc08[1 - self->unkc10] = entry->unk2;
        func_020202fc(6, self->unkc08[0]);
        func_020202fc(7, self->unkc08[1]);
        self->unkbc8 = 2;
        self->unkbcc = 0;
        break;
    }
    case 2: {
        int delay = self->unkbc4 == 0 ? 120 : 240;

        if (self->unkbcc == delay - 90) {
            Sound_PlayEffect(0x4d, -1, 0, 1);
        }
        if (self->unkbcc >= delay) {
            self->unkbc8 = 3;
            self->unkbcc = 0;
        }
        break;
    }
    case 3:
        if (self->unkbcc >= 60) {
            self->unkbc8 = 4;
            self->unkbcc = 0;
        }
        break;
    case 4: {
        int flags = Script_GetSharedValue(0);

        self->unkc10 = 1 - self->unkc10;
        func_020202fc(0, self->unkc10 == 0 ? flags & ~8 : flags | 8);
        self->unkc24 = 12;
        self->unkbbc = 0;
        data_ov020_02283560.unk4 = 1;
        return 0;
    }
    }
    self->unkbcc += 1;
    return 1;
}
