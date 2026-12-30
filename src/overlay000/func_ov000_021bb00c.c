typedef struct {
    unsigned short count;
} AnimationBank;

typedef struct CellBank CellBank;
typedef struct CellAnimation CellAnimation;

typedef struct {
    AnimationBank *unk0;
    CellBank *unk4;
    CellAnimation **unk8;
    int unkC;
    int unk10;
} Unk021bb00c;

typedef struct {
    char pad0[0x2c];
    char *unk2c;
} HeapInfo;

extern HeapInfo data_02096f64;
extern int func_0201bf60(CellBank **arg0, const char *arg1);
extern int func_0201befc(AnimationBank **arg0, const char *arg1);
extern CellAnimation *func_0201bfd4(int arg0);
extern void DC_StoreAll(void);
extern void *NNS_FndAllocFromExpHeapEx(void *heap, int requested, int align);
extern void func_02007564(void *arg0, int arg1);
extern void *NNS_G2dGetAnimSequenceByIdx(AnimationBank *bank, unsigned int index);
extern void NNS_G2dInitCellAnimation(CellAnimation *animation, const void *sequence, CellBank *cellBank);

void func_ov000_021bb00c(Unk021bb00c *arg0, const char *arg1, const char *arg2)
{
    int i;
    int count;
    AnimationBank *bank;
    CellBank *cellBank;
    CellAnimation **animations;
    CellAnimation **allocated;

    arg0->unkC = func_0201bf60(&arg0->unk4, arg1);
    arg0->unk10 = func_0201befc(&arg0->unk0, arg2);
    DC_StoreAll();
    bank = arg0->unk0;
    cellBank = arg0->unk4;
    count = bank->count;
    allocated = NNS_FndAllocFromExpHeapEx(data_02096f64.unk2c, count * 4, 4);
    if (allocated != 0)
        func_02007564(allocated, 0);
    arg0->unk8 = allocated;
    animations = arg0->unk8;
    for (i = 0; i < count; i++) {
        animations[i] = func_0201bfd4(1);
        NNS_G2dInitCellAnimation(animations[i], NNS_G2dGetAnimSequenceByIdx(bank, (unsigned short)i), cellBank);
    }
    DC_StoreAll();
}
