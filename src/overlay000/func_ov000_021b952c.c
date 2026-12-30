typedef struct {
    char pad0[0x10];
    unsigned short unk10;
    char pad12[0xe];
    unsigned short unk20;
    char pad22[0x10];
    unsigned short unk32;
} Data;

typedef struct {
    Data *unk0;
    void *unk4;
    void *unk8;
} Unk021b92ac;

typedef struct {
    char pad0[0x2c];
    char *unk2c;
} HeapInfo;

extern HeapInfo data_02096f64;
extern int func_ov000_021b9640(Data **p);
extern int func_ov000_021b9630(Data **p);
extern int func_ov000_021b9620(Data **p);
extern void func_02007320(void *p);
extern void NNS_FndFreeToExpHeap(char *o, int p);

int func_ov000_021b952c(Unk021b92ac *arg0)
{
    if (arg0->unk4 != 0 && (func_ov000_021b9640(&arg0->unk0) != 0 || func_ov000_021b9630(&arg0->unk0) != 0)) {
        void *old = arg0->unk4;
        func_02007320(old);
        NNS_FndFreeToExpHeap(data_02096f64.unk2c, (int)old);
        arg0->unk4 = 0;
    }
    if (arg0->unk8 != 0 && func_ov000_021b9620(&arg0->unk0) != 0) {
        void *old = arg0->unk8;
        func_02007320(old);
        NNS_FndFreeToExpHeap(data_02096f64.unk2c, (int)old);
        arg0->unk8 = 0;
    }
    return 1;
}
