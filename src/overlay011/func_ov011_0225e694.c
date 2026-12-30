typedef struct {
    char pad0[0xd44];
    unsigned char unkd44;
} Unk_0225d1d4;

extern Unk_0225d1d4 data_ov011_0226c2e4;

int func_ov011_0225e694(void)
{
    return data_ov011_0226c2e4.unkd44;
}
