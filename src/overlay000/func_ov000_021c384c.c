typedef struct {
    char pad0[0x30];
    int unk30;
} Unk_0225d1d4;

extern Unk_0225d1d4 data_ov000_0225d1d4;

int func_ov000_021c384c(void)
{
    return data_ov000_0225d1d4.unk30;
}
