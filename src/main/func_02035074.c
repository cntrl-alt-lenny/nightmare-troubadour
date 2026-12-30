typedef unsigned int u32;

typedef struct {
    int unk0;
    int unk4;
    u32 unk8;
    u32 unkC;
    u32 unk10;
} VramManagerState;

typedef u32 (*PlttVramAllocFunc)(u32 size, int b, int c);
typedef int (*PlttVramFreeFunc)(u32 key);

extern VramManagerState data_021ad900;
extern PlttVramAllocFunc gGfdPlttVramAlloc;
extern PlttVramFreeFunc gGfdFreePlttVram;

extern void func_02034ee4(void);
extern u32 func_02034f90(u32 size, int b, int c);
extern int func_02034f38(u32 key);

void func_02035074(u32 a, u32 b, u32 c, int useAsDefault) {
    data_021ad900.unk8 = a;
    data_021ad900.unkC = b;
    data_021ad900.unk10 = c;
    func_02034ee4();
    if (useAsDefault != 0) {
        gGfdPlttVramAlloc = func_02034f90;
        gGfdFreePlttVram = func_02034f38;
    }
}
