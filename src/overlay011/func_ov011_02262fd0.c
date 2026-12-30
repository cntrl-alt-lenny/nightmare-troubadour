typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u8 pad0[0xf4];
    u16 unkf4;
} Ov011_0227996c;

extern Ov011_0227996c data_ov011_0227996c;

u16 func_ov011_02262fd0(void) {
    return data_ov011_0227996c.unkf4;
}
