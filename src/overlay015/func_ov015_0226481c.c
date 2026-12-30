typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0x1c];
    u32 unk1C_0 : 8;
    u32 unk1C_8 : 4;
    u32 unk1C_12 : 9;
    u32 unk1C_21 : 1;
    u32 unk1C_22 : 1;
} UnkStruct;

void func_ov015_0226481c(UnkStruct *self, u32 value) {
    self->unk1C_22 = (u8)value;
}
