typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0x9f0];
    u32 unk9f0_0 : 4;
    u32 unk9f0_4 : 28;
} Ov011_0227906c;

typedef struct {
    u8 pad0[0xc9f0];
    u32 unkc9f0_0 : 4;
    u32 unkc9f0_4 : 4;
    u32 unkc9f0_8 : 4;
    u32 unkc9f0_12 : 20;
} Ov011_0226d06c;

extern Ov011_0227906c data_ov011_0227906c;
extern Ov011_0226d06c data_ov011_0226d06c;

int func_ov011_02262fe0(void) {
    Ov011_0226d06c *data = &data_ov011_0226d06c;
    int result = 1;
    int inRange;

    if (data_ov011_0227906c.unk9f0_0 != 0) {
        return result;
    }
    if (data->unkc9f0_4 != 0) {
        return result;
    }
    inRange = 0;
    if (data->unkc9f0_8 != 0 && data->unkc9f0_8 <= 3) {
        inRange = 1;
    }
    if (!inRange) {
        result = 0;
    }
    return result;
}
