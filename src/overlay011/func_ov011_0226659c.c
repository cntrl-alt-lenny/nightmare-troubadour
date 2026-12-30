typedef unsigned char u8;
typedef unsigned int u32;

#define ARRAY_COUNT(array) (sizeof(array) / sizeof((array)[0]))

typedef struct {
    u8 pad0[0xdc];
} Object;

typedef struct {
    Object unk0;
    u8 paddc[8];
} UnkE4;

typedef struct {
    Object unk0;
    Object unkdc;
    u8 pad1b8[8];
} Unk1c0;

typedef struct {
    Object unk0;
    u8 paddc[0x6e0];
    Object unk7bc[4];
    Object unkb2c[6];
    Object unk1054[3];
    UnkE4 unk12e8[6];
    Unk1c0 unk1840[1];
    u8 pad1a00[0x388];
    Object unk1d88[6];
} UnkStruct_0227b6c8;

extern Object data_ov011_0227d0cc[];
extern UnkStruct_0227b6c8 data_ov011_0227b6c8;
extern Object data_ov011_0227b7a4[8];
extern void func_ov011_0226a244(Object *objs);
extern int func_ov000_021bb1ec(Object *obj);

int func_ov011_0226659c(void) {
    int j;
    int k;
    UnkE4 *entry;
    Unk1c0 *pair;
    int i;
    UnkStruct_0227b6c8 *ptr = &data_ov011_0227b6c8;

    func_ov011_0226a244(data_ov011_0227d0cc);
    func_ov000_021bb1ec(&ptr->unk0);
    for (i = 0; i < ARRAY_COUNT(data_ov011_0227b7a4); i++) {
        func_ov000_021bb1ec(&data_ov011_0227b7a4[i]);
    }
    for (i = 0; i < ARRAY_COUNT(ptr->unk7bc); i++) {
        func_ov000_021bb1ec(&ptr->unk7bc[i]);
    }
    for (i = 0; i < ARRAY_COUNT(ptr->unkb2c); i++) {
        func_ov000_021bb1ec(&ptr->unkb2c[i]);
    }
    for (i = 0; i < ARRAY_COUNT(ptr->unk1054); i++) {
        func_ov000_021bb1ec(&ptr->unk1054[i]);
    }
    entry = ptr->unk12e8;
    for (j = 0; j < ARRAY_COUNT(ptr->unk12e8); j++, entry++) {
        func_ov000_021bb1ec(&entry->unk0);
    }
    for (i = 0; i < ARRAY_COUNT(ptr->unk1d88); i++) {
        func_ov000_021bb1ec(&ptr->unk1d88[i]);
    }
    pair = ptr->unk1840;
    for (k = 0; k < ARRAY_COUNT(ptr->unk1840); k++, pair++) {
        func_ov000_021bb1ec(&pair->unk0);
        func_ov000_021bb1ec(&pair->unkdc);
    }
    return 1;
}
