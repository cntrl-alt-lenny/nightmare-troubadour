typedef struct {
    char pad0[0x4bc];
    unsigned char unk4bc;
} Unk_0225d1d4;

extern Unk_0225d1d4 data_ov015_0226b4a8;

int func_ov015_022611e4(void)
{
    return data_ov015_0226b4a8.unk4bc == 0;
}
