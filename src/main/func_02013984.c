typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 unk0;
    u16 unk2;
} UnkStruct_0206176c_14;

typedef struct {
    u16 unk0[5];
    u16 unka[5];
    UnkStruct_0206176c_14 unk14[3];
} UnkStruct_0206176c;

typedef struct {
    int unk0;
    int unk4;
    int unk8;
    int unkc;
    u32 unk10_0 : 8;
    u32 unk10_8 : 16;
    u32 unk10_24 : 6;
    u32 unk10_30 : 2;
    u16 unk14;
    u16 unk16;
    int unk18;
} UnkStruct_020138e4;

typedef struct {
    char pad0[0x3c0];
    UnkStruct_020138e4 unk3c0;
} UnkStruct_02019a88;

typedef struct {
    int unk0;
    u32 version : 3;
    u32 unk4_3 : 1;
    u32 unk4_4 : 28;
} Struct_02096fa8;

extern Struct_02096fa8 data_02096fa8;

extern UnkStruct_02019a88 *func_02019a88(void);
extern UnkStruct_0206176c *func_02019aac(int id);
extern void func_02027d90(int language);
extern u8 func_020275d8(int id);
extern int func_02013c44(int id);
extern int func_02018ce0(void);
extern unsigned char func_02007704(int id);
extern void func_02027bd4(void);
extern int rand(void);

int func_02013984(int id) {
    int first[5];
    int pairs[5];
    int second[5];
    UnkStruct_020138e4 *a = &func_02019a88()->unk3c0;
    UnkStruct_0206176c *entry = func_02019aac(id);
    int firstCount = 0;
    int pairCount = 0;
    int secondCount = 0;
    int usePair = 0;
    u32 i;

    func_02027d90(data_02096fa8.version);
    for (i = 0; i < 5; i++) {
        int card = entry->unk0[i];

        if (card != 0) {
            int left = func_020275d8(card) - func_02013c44(card);

            if (left > 0) {
                first[firstCount++] = i;
            }
        }
        if (entry->unka[i] != 0) {
            second[secondCount++] = i;
        }
    }
    if (func_02018ce0() >= 10) {
        for (i = 0; i < 3; i++) {
            int card = entry->unk14[i].unk0;
            int left = func_020275d8(card) - func_02013c44(card);

            if (left > 0) {
                int usable = 1;

                switch (entry->unk14[i].unk2) {
                case 0x1386:
                    usable = func_02007704(id) & 2 ? usable : 0;
                    break;
                case 0x1387:
                    usable = func_02007704(id) & 1 ? usable : 0;
                    break;
                case 0x1388:
                    usable = func_02007704(id) & 4 ? usable : 0;
                    break;
                }
                if (usable) {
                    pairs[pairCount++] = i;
                }
            }
        }
    }
    if (firstCount == 0 && pairCount == 0) {
        func_02027bd4();
        return 0;
    }
    if (pairCount > 0 && firstCount > 0) {
        if (rand() * 100 / 32768 < 50) {
            usePair = 1;
        }
    } else if (pairCount > 0) {
        usePair = 1;
    }
    if (usePair) {
        int index = pairs[pairCount * rand() / 32768];

        a->unk14 = entry->unk14[index].unk0;
        a->unk16 = entry->unk14[index].unk2;
    } else {
        a->unk14 = entry->unk0[first[firstCount * rand() / 32768]];
        a->unk16 = entry->unka[second[secondCount * rand() / 32768]];
    }
    func_02027bd4();
    a->unk10_24 = id;
    return 1;
}
