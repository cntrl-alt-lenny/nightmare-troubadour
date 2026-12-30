typedef struct {
    char pad0[0x4b8];
    int unk4b8;
} Unk_0225d1d4;

extern Unk_0225d1d4 data_ov015_0226b4a8;

int func_ov015_0226159c(void)
{
    return data_ov015_0226b4a8.unk4b8;
}
