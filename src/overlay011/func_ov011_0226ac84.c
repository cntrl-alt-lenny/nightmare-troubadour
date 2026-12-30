typedef unsigned int u32;
typedef unsigned char u8;

typedef struct {
    u8 pad0[0x330];
    u32 unk330_0 : 8;
    u32 unk330_8 : 1;
} Ov011_0227d6c8;

extern Ov011_0227d6c8 data_ov011_0227d6c8;

u32 func_ov011_0226ac84(void) {
    return data_ov011_0227d6c8.unk330_8;
}
