typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0x4ac];
    u32 unk4AC_0 : 2;
    u32 unk4AC_2 : 2;
    u32 unk4AC_4 : 8;
    u32 unk4AC_12 : 8;
    u32 unk4AC_20 : 12;
    u32 unk4B0_0 : 16;
    u32 unk4B0_16 : 4;
} Ov000State;

extern Ov000State data_ov015_0226b4a8;

void func_ov015_0226171c(int value) {
    data_ov015_0226b4a8.unk4AC_12 = (u8)value;
    data_ov015_0226b4a8.unk4B0_16 = 0;
}
