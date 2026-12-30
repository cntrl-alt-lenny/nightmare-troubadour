typedef unsigned char u8;

typedef struct {
    u8 pad0[0x20];
    u8 unk20;
} Ov015Object;

u8 func_ov015_02264838(Ov015Object *obj) {
    return obj->unk20;
}
