typedef struct {
    char pad0[0x32];
    unsigned short unk32;
} Data;

int func_ov000_021b9620(Data **p)
{
    return (*p)->unk32 & 1;
}
