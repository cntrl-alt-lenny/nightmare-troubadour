typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 1;
    u32 unk0_14 : 8;
    u32 unk0_22 : 7;
    u32 unk0_29 : 3;
    u32 pad4[2];
    int unkC;
    u16 unk10;
    u16 chain;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021c45c8(int player, int cardId);
extern void func_ov020_021da788(int player, int slot, int bit, int enabled);
extern void func_ov020_021d3e44(int player, int slot, int value);
extern int func_ov020_021e04ec(u32 packed, int copy, int value);
extern void func_ov020_021d3e0c(int player, int slot, int amount);

void func_ov020_0222a444(int player) {
    int slot;
    int id;

    if (func_ov020_021c45c8(player, 0x1354) == 0) {
        return;
    }
    for (slot = 5; slot <= 10; slot++) {
        id = func_ov020_021ca8b8(player, slot)->unk0;
        if (id == 0x1354) {
            if (~((func_ov020_021ca8b8(player, slot)->unk14 >> 1) & 1) &
                    (func_ov020_021ca8b8(player, slot)->unkC &
                     ~((func_ov020_021ca8b8(player, slot)->unk14 >> 5) & 1))) {
                if (!((func_ov020_021ca8b8(player, slot)->unk14 >> 4) & 1)) {
                    func_ov020_021da788(player, slot, 4, 1);
                    func_ov020_021d3e44(player, slot, 0);
                    func_ov020_021e04ec(
                            (((unsigned int)player << 31) & 0x80000000) | 0x3a200000 | (((u32)slot << 16) & 0x1f0000) | (id & 0xffff),
                            (u16)(func_ov020_021ca8b8(player, slot)->unk0_13 +
                                  func_ov020_021ca8b8(player, slot)->unk0_22 * 2),
                            (u16)(player & 0xff));
                } else {
                    func_ov020_021d3e0c(player, slot, 1);
                }
            }
        }
    }
}
