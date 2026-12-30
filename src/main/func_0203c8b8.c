typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    char pad0[6];
    u16 unk6;
    char pad8[0xc];
    u16 unk14[1];
} JointAnm;

typedef struct AnmObj {
    int unk0;
    int unk4;
    JointAnm *unk8;
    void *unkC;
    struct AnmObj *next;
    char pad14[5];
    u8 unk19;
    u16 unk1A[1];
} AnmObj;

typedef struct {
    char pad0[0x17];
    u8 unk17;
    u8 unk18;
} Model;

typedef union {
    short s;
    u16 u;
} FillValue;

extern void *data_0209376c;

extern void MIi_CpuClear16(unsigned short value, void *dst, int size);

void func_0203c8b8(AnmObj *obj, JointAnm *anm, Model *model) {
    FillValue fill;
    u32 i;
    u16 *offsets;

    obj->unk8 = anm;
    obj->unkC = data_0209376c;
    obj->unk19 = model->unk17;
    fill.s = 0;
    MIi_CpuClear16(fill.u, obj->unk1A, obj->unk19 * sizeof(u16));
    offsets = anm->unk14;
    for (i = 0; i < anm->unk6; i++) {
        obj->unk1A[i] = (*(u32 *)((u8 *)anm + offsets[i]) >> 24) | 0x100;
    }
}
