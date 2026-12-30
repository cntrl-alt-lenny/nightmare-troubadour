typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0x9ec];
    u32 unk9ec_0 : 16;
    u32 unk9ec_16 : 4;
    u32 unk9ec_20 : 12;
} Ov011_0227906c;

typedef struct {
    u8 pad0[0xc9ec];
    u32 unkc9ec_0 : 16;
    u32 unkc9ec_16 : 4;
    u32 unkc9ec_20 : 12;
} Ov011_0226d06c;

extern Ov011_0227906c data_ov011_0227906c;
extern Ov011_0226d06c data_ov011_0226d06c;

int func_ov011_02264ca0(void) {
    Ov011_0226d06c *data = &data_ov011_0226d06c;

    if (data_ov011_0227906c.unk9ec_16 == 2 || data->unkc9ec_16 == 3) {
        return 1;
    }
    return 0;
}
