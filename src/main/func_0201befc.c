typedef struct G2dBinaryFile G2dBinaryFile;

typedef struct {
    char pad0[0x2c];
    void *unk2c;
} HeapInfo;

extern HeapInfo data_02096f64;

extern void *func_0201bfc4(const char *path);
extern int G2d_UnpackAnimationBank(G2dBinaryFile *container, void **out);
extern void func_02007320(void *p);
extern void NNS_FndFreeToExpHeap(void *heap, void *block);

void *func_0201befc(void **colours, const char *path) {
    void *file = func_0201bfc4(path);

    if (file != 0) {
        if (G2d_UnpackAnimationBank(file, colours) != 0) {
            return file;
        }
        func_02007320(file);
        NNS_FndFreeToExpHeap(data_02096f64.unk2c, file);
    }
    return 0;
}
