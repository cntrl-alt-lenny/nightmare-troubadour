typedef struct {
    char pad0[0x1f];
    unsigned char unk1F;
} Unk_0225d1d4;

extern Unk_0225d1d4 data_ov000_0225d1d4;

int func_ov000_021c3514(void)
{
    return data_ov000_0225d1d4.unk1F == 0;
}
