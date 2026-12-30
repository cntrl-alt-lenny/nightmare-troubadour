typedef unsigned short u16;

typedef struct {
    char pad0[4];
    u16 unk4;
} UnkInner;

typedef struct {
    int unk0;
    char pad4[4];
    UnkInner *unk8;
} UnkData;

typedef struct {
    UnkData *unk0;
} Unk;

int func_ov000_021b8c54(Unk *obj) {
    return obj->unk0->unk8->unk4 << 12;
}
