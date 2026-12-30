typedef unsigned int u32;

typedef struct {
    char pad0[0x5fc];
    int unk5fc;
    char pad600[0x604];
    u32 unkc04[20];
    u32 unkc54;
} Struct_02096fa8;

typedef struct {
    char pad0[0xb4];
    int unkb4[62];
    int unk1ac;
    int unk1b0;
    int unk1b4[5];
    char pad1c8[8];
    int unk1d0;
} UnkStruct;

extern Struct_02096fa8 data_02096fa8;
extern u32 data_02097b0c[];
extern int func_020274c8(int arg0);
extern void func_02027538(int arg0, int arg1);

int func_ov005_021bc030(UnkStruct *self) {
    int won[4];
    int lost[4];
    int index;
    int mask;
    int value;
    int shift;
    int i;
    int points;

    for (i = 0; i < 4; i++) {
        won[i] = 0;
        lost[i] = 0;
    }
    won[0] = 1;
    won[self->unk1d0] = 1;
    for (i = 0; i < 5; i++) {
        index = i == 4 ? self->unk1d0 : 0;
        if (func_020274c8(self->unk1b4[i]) == 0) {
            won[index] = 0;
            lost[index] = 1;
        }
    }
    for (i = 0, shift = 0; i < 4; i++, shift += 8) {
        mask = 0xff << shift;
        value = (data_02096fa8.unkc04[self->unkb4[self->unk1ac]] & mask) >> shift;
        if (won[i]) {
            value++;
            if (value >= 0x100) {
                value = 0xff;
            }
        } else if (lost[i]) {
            value = 0;
        }
        data_02096fa8.unkc04[self->unkb4[self->unk1ac]] &= ~mask;
        data_02096fa8.unkc04[self->unkb4[self->unk1ac]] |= value << shift;
    }
    for (i = 0; i < 5; i++) {
        func_02027538(self->unk1b4[i], 1);
    }
    points = data_02096fa8.unk5fc - 0x96;
    if (points < 0) {
        points = 0;
    }
    data_02096fa8.unk5fc = points;
    data_02097b0c[self->unkb4[self->unk1ac]] |= 1 << self->unk1b0;
    data_02096fa8.unkc54 |= 1 << self->unkb4[self->unk1ac];
    return 1;
}
