typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    char name[16];
} DictName;

typedef struct {
    u16 entrySize;
    u16 namesOffset;
} DictEntries;

typedef struct {
    u8 unk0;
    u8 count;
    char pad2[4];
    u16 entriesOffset;
} Dict;

typedef struct {
    char pad0[0xc];
    Dict unkC;
} MaterialAnm;

typedef struct {
    char pad0[4];
    Dict unk4;
} MaterialSet;

typedef struct {
    char pad0[8];
    u32 unk8;
    char padC[0xb];
    u8 unk17;
    u8 unk18;
} Model;

typedef struct AnmObj {
    int unk0;
    int unk4;
    MaterialAnm *unk8;
    void *unkC;
    struct AnmObj *next;
    char pad14[5];
    u8 unk19;
    u16 unk1A[1];
} AnmObj;

typedef union {
    short s;
    u16 u;
} FillValue;

extern void *data_02093774;

extern void MIi_CpuClear16(unsigned short value, void *dst, int size);
extern int func_0203ae08(Dict *dict, DictName *name);

static inline DictName *GetDictName(Dict *dict, u32 index) {
    DictEntries *entries = (DictEntries *)((u8 *)dict + dict->entriesOffset);

    return (DictName *)((u8 *)entries + entries->namesOffset) + index;
}

void func_0203d364(AnmObj *obj, MaterialAnm *anm, Model *model) {
    FillValue fill;
    MaterialSet *materials = (MaterialSet *)((u8 *)model + model->unk8);
    u32 i;

    obj->unkC = data_02093774;
    obj->unk19 = model->unk18;
    obj->unk8 = anm;
    fill.s = 0;
    MIi_CpuClear16(fill.u, obj->unk1A, obj->unk19 * sizeof(u16));
    for (i = 0; i < anm->unkC.count; i++) {
        int index = func_0203ae08(&materials->unk4, GetDictName(&anm->unkC, i));

        if (index >= 0) {
            obj->unk1A[index] = i | 0x100;
        }
    }
}
