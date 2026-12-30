typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    char pad0[0x2c];
    char *unk2c;
} HeapInfo;

typedef struct {
    u8 pad0[0xc9c];
    void *unkC9C[0x80];
} Ov015Work;

extern Ov015Work data_ov015_0226a4a8;
extern void *data_ov015_0226b118[];
extern HeapInfo data_02096f64;
extern void func_02007320(void *p);
extern void NNS_FndFreeToExpHeap(char *o, int p);
extern void func_ov015_022629c4(void);

int func_ov015_02262474(void) {
    Ov015Work *work = &data_ov015_0226a4a8;
    u32 i;
    void **files = data_ov015_0226b118;
    void *file;
    void **blocks;
    void *block;
    u32 j;

    for (i = 0; i < 11; i++) {
        file = files[i];
        if (file != 0) {
            func_02007320(file);
            NNS_FndFreeToExpHeap(data_02096f64.unk2c, (int)file);
            files[i] = 0;
        }
    }
    blocks = work->unkC9C;
    for (j = 0; j < 0x80; j++) {
        block = blocks[j];
        if (block != 0) {
            func_02007320(block);
            NNS_FndFreeToExpHeap(data_02096f64.unk2c, (int)block);
            blocks[j] = 0;
        }
    }
    func_ov015_022629c4();
    return 1;
}
