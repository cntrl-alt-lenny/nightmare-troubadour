typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern int func_ov020_021c4a40(int a, int b, u32 c);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021e04ec(u32 packed, int copy, int value);
extern void func_ov020_021da788(int player, int slot, int bit, int enabled);
extern void func_ov020_021d3e0c(int player, int slot, int amount);

void func_ov020_02228bcc(int player) {
    int side = 1 - player;
    int slot;

    for (slot = 5; slot < 10; slot++) {
        if (func_ov020_021c4a40(side, slot, 0x159b) != 0) {
            if (((func_ov020_021ca8b8(side, slot)->unk14 >> 4) & 1) == 0) {
                if (func_ov020_021e04ec((((u32)side << 31) & 0x80000000) | 0x200000 |
                                                (((u32)slot << 16) & 0x1f0000) | 0x159b,
                            (u16)(func_ov020_021ca8b8(side, slot)->player +
                                  func_ov020_021ca8b8(side, slot)->index * 2),
                            0) != 0) {
                    func_ov020_021da788(side, slot, 4, 1);
                    func_ov020_021d3e0c(side, slot, 1);
                }
            } else {
                func_ov020_021d3e0c(side, slot, 1);
            }
        }
    }
}
