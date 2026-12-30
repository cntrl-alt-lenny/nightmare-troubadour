typedef struct {
    char pad0[0x2c];
    char *unk2c;
} Struct_02096f64;

extern Struct_02096f64 data_02096f64;
extern int *data_ov000_0225dcbc;
extern char *data_ov000_0225dcc0;

extern void func_02007320(void *arg0);
extern void NNS_FndFreeToExpHeap(char *o, int p);

void func_ov000_021c4134(void) {
    int *offsets = data_ov000_0225dcbc;
    char *text;

    if (offsets == 0) {
        return;
    }
    func_02007320(offsets);
    NNS_FndFreeToExpHeap(data_02096f64.unk2c, (int)offsets);
    text = data_ov000_0225dcc0;
    func_02007320(text);
    NNS_FndFreeToExpHeap(data_02096f64.unk2c, (int)text);
    data_ov000_0225dcbc = 0;
    data_ov000_0225dcc0 = 0;
}
