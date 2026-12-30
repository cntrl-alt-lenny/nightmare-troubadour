typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u8 pad0[0xf4];
    u16 unkf4;
} Ov011_0227996c;

typedef struct {
    u8 pad0[0x14];
    u16 unk14;
} Ov011_0227906c;

extern Ov011_0227996c data_ov011_0227996c;
extern Ov011_0227906c data_ov011_0227906c;

void func_ov011_02262fac(int value) {
    u16 id = value;

    data_ov011_0227996c.unkf4 = id;
    data_ov011_0227906c.unk14 = id;
}
