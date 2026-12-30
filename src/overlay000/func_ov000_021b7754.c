typedef unsigned short u16;

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
} Entry;

typedef struct {
    char pad0[0x18];
    unsigned int unk18_0 : 29;
    unsigned int unk18_29 : 3;
    char pad1c[0x10];
    Entry unk2c;
    Entry unk34[8];
} Ov000Unk;

void func_ov000_021b7754(Ov000Unk *obj) {
    int index = obj->unk18_29;

    obj->unk34[index] = obj->unk2c;
    obj->unk18_29 = (index + 1) % 8;
}
