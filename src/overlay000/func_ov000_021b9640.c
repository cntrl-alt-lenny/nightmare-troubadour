typedef struct {
    char pad0[0x20];
    unsigned short unk20;
} Data;

int func_ov000_021b9640(Data **p)
{
    return (*p)->unk20 & 1;
}
