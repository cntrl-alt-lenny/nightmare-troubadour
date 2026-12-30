typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 unk0;
    char unk4;
    char pad5;
    char unk6[0x11];
    char unk17;
    char pad18[0x10];
} ListRow;

typedef struct {
    char pad0[0x40];
    int unk40;
    char pad44[4];
    int unk48;
    char pad4c[0xc];
    int unk58;
    int unk5c;
    int unk60;
    char pad64[8];
    int unk6c;
    char pad70[0x2c];
    ListRow unk9c[4];
} UnkOv022_02267e44;

typedef struct {
    char pad0[0x14];
    u16 unk14;
} Unk02094e60;

typedef struct {
    char pad0[0xba8];
    char unkBA8[2];
    char padBAA[0x15e];
    int unkD08;
} SharedState;

typedef struct {
    char pad0[0x5cc];
    u8 unk5cc_0 : 3;
    u8 unk5cc_3 : 3;
} Struct_02096fa8;

extern UnkOv022_02267e44 data_ov022_02267e44;
extern Unk02094e60 data_02094e60;
extern SharedState gSharedState;
extern Struct_02096fa8 data_02096fa8;
extern char data_02094d0a[];
extern char data_02094d22[];
extern char data_02097575[];

extern void func_ov022_02261044(int index, ListRow *row);
extern int func_020275d8(int id);
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);
extern char *strcpy(char *dst, const char *src);
extern void func_02019f5c(int index);

void func_ov022_02260f14(int index) {
    ListRow row;
    UnkOv022_02267e44 *scene = &data_ov022_02267e44;

    func_ov022_02261044(index, &row);
    if (row.unk0 >= 0xfa0) {
        if (func_020275d8(row.unk0) < 3) {
            data_02094e60.unk14 = row.unk0;
            gSharedState.unkD08 = 3 - func_020275d8(row.unk0);
            scene->unk40 = 8;
        } else {
            Sound_PlayEffect(0x46, -1, 0, 1);
            return;
        }
    } else {
        gSharedState.unkBA8[0] = row.unk4;
        gSharedState.unkBA8[1] = data_02096fa8.unk5cc_3;
        strcpy(data_02094d0a, row.unk6);
        strcpy(data_02094d22, data_02097575);
        func_02019f5c(index);
        scene->unk6c = index;
        scene->unk9c[scene->unk6c % 4].unk0 = 3;
        scene->unk58 = 0;
        scene->unk60 = 0;
        scene->unk5c = 0;
        scene->unk48 = 2;
    }
    Sound_PlayEffect(0x3a, -1, 0, 1);
}
