typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0xa08];
    u32 unkA08;
    u32 unkA0C;
    u8 padA10[8];
    int unkA18;
    u8 padA1C[0x10];
    int unkA2C;
} Unk_0228204c;

typedef struct {
    u8 pad0[0x4cc];
    int unk4CC;
} UnkState;

extern Unk_0228204c data_ov020_0228204c;
extern UnkState data_ov020_02280274;

extern void func_ov020_0222d474(int activate, int reply, void *previous);
extern void Ov020_PayChainEnergyCost(int player);
extern void func_ov020_021dffbc(u32 effect, u16 copy, void *previous);
extern void func_ov020_021e0254(u32 effect, u16 copy);

void func_ov020_0222d5d8(void *previous) {
    if (data_ov020_0228204c.unkA08 == 0xfee) {
        func_ov020_0222d474(1, 0, 0);
        return;
    }
    data_ov020_02280274.unk4CC = 1;
    Ov020_PayChainEnergyCost(data_ov020_0228204c.unkA2C);
    if (previous != 0) {
        func_ov020_021dffbc((((u32)data_ov020_0228204c.unkA2C << 31) & 0x80000000) | 0x4e0000 |
                        (data_ov020_0228204c.unkA08 & 0xffff),
                data_ov020_0228204c.unkA0C, previous);
    } else {
        func_ov020_021e0254((((u32)data_ov020_0228204c.unkA2C << 31) & 0x80000000) | 0x4e0000 |
                        (data_ov020_0228204c.unkA08 & 0xffff),
                data_ov020_0228204c.unkA0C);
    }
    data_ov020_0228204c.unkA18 = 0;
}
