typedef unsigned int u32;

typedef struct {
    int unk0;
    u32 unk4;
    u32 unk8;
} UnkTexture;

typedef struct {
    char pad0[0x2c];
    char *unk2c;
} HeapInfo;

extern HeapInfo data_02096f64;
extern void *func_02006d98(const char *path, int mode);
extern u32 func_02034dbc(u32 size, int b, int c);
extern u32 func_02034f90(u32 size, int b, int c);
extern void func_0201a80c(void *file, u32 texAddr, u32 plttAddr);
extern void func_02007320(void *p);
extern void NNS_FndFreeToExpHeap(char *o, int p);

void func_ov001_02261708(UnkTexture *texture, const char *path, int size) {
    void *file = func_02006d98(path, 4);

    texture->unk0 = size;
    texture->unk4 = func_02034dbc(size * size, 0, 0);
    texture->unk8 = func_02034f90(0x200, 0, 0);
    func_0201a80c(file, (texture->unk4 & 0xffff) << 3, (texture->unk8 & 0xffff) << 3);
    func_02007320(file);
    NNS_FndFreeToExpHeap(data_02096f64.unk2c, (int)file);
}
