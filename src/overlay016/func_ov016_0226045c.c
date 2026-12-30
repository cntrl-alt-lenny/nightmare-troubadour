typedef struct {
    char pad0[0x898];
    signed char unk898;
    char pad899[7];
    void *unk8a0;
} Ov016Work;

typedef struct {
    char pad0[0x40];
    const char *unk40[0x2e];
} Ov016Record;

typedef struct {
    char pad0[0x2c];
    char *unk2c;
} HeapInfo;

extern Ov016Work data_ov016_02269080;
extern Ov016Record data_ov016_02262f4c[];
extern HeapInfo data_02096f64;
extern void func_02007320(void *p);
extern void NNS_FndFreeToExpHeap(char *o, int p);
extern void *func_02006d98(const char *path, int mode);

void func_ov016_0226045c(int index) {
    Ov016Work *work = &data_ov016_02269080;
    Ov016Record *record = &data_ov016_02262f4c[work->unk898];
    const char *path = record->unk40[index];

    if (work->unk8a0 != 0) {
        void *old = work->unk8a0;

        func_02007320(old);
        NNS_FndFreeToExpHeap(data_02096f64.unk2c, (int)old);
    }
    work->unk8a0 = func_02006d98(path, 4);
}
