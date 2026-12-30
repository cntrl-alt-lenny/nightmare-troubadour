typedef struct {
    char pad0[0xd40];
    int unkd40;
    int unkd44_0 : 8;
    int unkd44_8 : 4;
} Work;

extern Work data_ov011_0226c2e4;

int func_ov011_0225ea50(void)
{
    return data_ov011_0226c2e4.unkd44_8;
}
