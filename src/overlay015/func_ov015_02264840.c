typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0x20];
    u32 unk20 : 8;
    u32 unkD1 : 8;
    u32 unkD2_0 : 1;
    u32 unkD2_1 : 1;
    u32 unkD2_2 : 1;
    u32 unkD2_3 : 1;
} UnkStruct;

void func_ov015_02264840(UnkStruct *self, u32 value) {
    self->unk20 = value;
}
