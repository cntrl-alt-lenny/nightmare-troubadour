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

u32 func_ov015_0226480c(UnkStruct *self) {
    return self->unk1C_21;
}
