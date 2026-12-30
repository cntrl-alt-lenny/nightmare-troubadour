typedef struct {
    char pad0[0x2c];
    unsigned char unk2C;
} Unk_0225d1d4;

extern Unk_0225d1d4 data_ov000_0225d1d4;

int func_ov000_021c383c(void)
{
    return data_ov000_0225d1d4.unk2C;
}
