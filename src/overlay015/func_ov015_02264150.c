typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    int unk0;
    int unk4;
    int unk8;
} Unk02264150Sub;

typedef struct {
    u8 pad0[0xc];
    Unk02264150Sub unkC;
    u32 unk18_0 : 1;
} Unk02264150;

void func_ov015_02264150(Unk02264150 *obj, Unk02264150Sub *src) {
    obj->unkC = *src;
    obj->unk18_0 = 1;
}
