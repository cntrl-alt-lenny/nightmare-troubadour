typedef unsigned int u32;

typedef struct {
    u32 unk0;
    u32 unk4_0 : 9;
    u32 unk4_9 : 8;
    u32 unk4_17 : 15;
} Entry;

int func_ov017_02260240(const Entry *a, const Entry *b)
{
    return a->unk4_9 - b->unk4_9;
}
