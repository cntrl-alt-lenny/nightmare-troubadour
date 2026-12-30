typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u8 pad0[0x17];
    u8 unk17;
} ModelInfo;

typedef struct {
    u8 pad0[8];
    void *unk8;
    void *unkC;
    u8 pad10[9];
    u8 unk19;
    u16 unk1A[];
} AnmObj;

extern void *data_02091ea8;

void func_0203b34c(AnmObj *obj, void *anm, const ModelInfo *info) {
    unsigned int i;

    obj->unkC = data_02091ea8;
    obj->unk19 = info->unk17;
    obj->unk8 = anm;
    for (i = 0; i < obj->unk19; i++) {
        obj->unk1A[i] = i | 0x100;
    }
}
