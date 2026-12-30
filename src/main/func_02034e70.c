typedef unsigned int u32;

typedef struct {
    u32 pad0[3];
    u32 unkC;
    u32 unk10;
    void *unk14;
    u32 unk18;
} Unk021ad8e4;

typedef u32 (*AllocFunc)(u32 size, int b, int c);
typedef int (*FreeFunc)(u32 key);

extern Unk021ad8e4 data_021ad8e4;
extern AllocFunc gNNS_GfdTexVramAllocFunc;
extern FreeFunc gGfdFreeTexVramFunc;

extern void func_02034b34(void);
extern u32 func_02034dbc(u32 size, int b, int c);
extern int func_02034d2c(u32 key);

void func_02034e70(u32 a, u32 b, void *c, u32 d, int setDefault) {
    data_021ad8e4.unkC = a;
    data_021ad8e4.unk10 = b;
    data_021ad8e4.unk14 = c;
    data_021ad8e4.unk18 = d;
    func_02034b34();
    if (setDefault != 0) {
        gNNS_GfdTexVramAllocFunc = func_02034dbc;
        gGfdFreeTexVramFunc = func_02034d2c;
    }
}
