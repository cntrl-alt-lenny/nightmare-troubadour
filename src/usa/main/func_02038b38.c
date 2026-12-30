typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct Model {
    int unk0;
    int unk4;
    u32 unk8;
    char padC[0xc];
    u8 unk18;
} Model;

typedef struct Dict {
    char pad0[6];
    u16 unk6;
} Dict;

typedef struct DictEntries {
    u16 unk0;
    u16 unk2;
    u8 unk4[4];
} DictEntries;

typedef struct MaterialSet {
    u16 unk0;
    u16 unk2;
    Dict unk4;
} MaterialSet;

typedef struct Material {
    int unk0;
    u32 unk4;
    u32 unk8;
    u32 unkC;
} Material;

static inline void *GetData(const Dict *dict, u32 index) {
    DictEntries *entries = (DictEntries *)((u8 *)dict + dict->unk6);
    return entries->unk4 + entries->unk0 * index;
}

static inline Material *GetMaterial(const MaterialSet *set, u32 index) {
    return (Material *)((u8 *)set + *(u32 *)GetData(&set->unk4, index));
}

static inline MaterialSet *GetMaterialSet(const Model *model) {
    return (MaterialSet *)((u8 *)model + model->unk8);
}

void func_02038b38(Model *model, u32 index, int value) {
    Material *material = GetMaterial(GetMaterialSet(model), index);

    material->unkC = (material->unkC & ~0x3f000000) | (value << 24);
}
