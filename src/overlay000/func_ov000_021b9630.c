typedef struct {
    char pad0[0x10];
    unsigned short unk10;
} Data;

int func_ov000_021b9630(Data **p)
{
    return (*p)->unk10 & 1;
}
