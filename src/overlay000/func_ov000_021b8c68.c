typedef struct {
    int unk0;
} UnkData;

typedef struct {
    UnkData *unk0;
} Unk;

int func_ov000_021b8c68(Unk *obj) {
    return obj->unk0->unk0;
}
