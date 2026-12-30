typedef struct {
    int unk0;
} UnkData;

typedef struct {
    UnkData *unk0;
} Unk;

void func_ov000_021b8c74(Unk *obj, int value) {
    obj->unk0->unk0 = value;
}
