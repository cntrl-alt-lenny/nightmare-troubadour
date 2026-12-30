typedef struct {
    char pad0[0x9ec];
    unsigned int unk9ec_0 : 16;
    unsigned int unk9ec_16 : 4;
    unsigned int unk9ec_20 : 8;
    unsigned int unk9ec_28 : 4;
} Work;

extern Work data_ov011_0227906c;

unsigned int func_ov011_02260584(void)
{
    return data_ov011_0227906c.unk9ec_16;
}
