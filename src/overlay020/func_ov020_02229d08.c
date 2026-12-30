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
    u16 pad12;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0x9b0];
    int unk9b0;
} Unk_0228204c;

typedef union {
    struct {
        u32 unk0 : 8;
        u32 unk0_8 : 1;
        u32 unk0_9 : 23;
    } bits;
    int raw;
} UnkDetail;

extern Unk_0228204c data_ov020_0228204c;
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern void func_ov020_021d3e44(int player, int slot, int value);
extern int func_ov020_021e04ec(u32 packed, int copy, int value);

int func_ov020_02229d08(void) {
    int changed = 0;
    int pass, player, slot;
    u32 id;
    u16 count;

    for (pass = 0; pass < 2; pass++) {
        player = data_ov020_0228204c.unk9b0 ^ pass;
        for (slot = 5; slot < 10; slot++) {
            id = func_ov020_021ca8b8(player, slot)->unk0;
            count = func_ov020_021ca8b8(player, slot)->unk10;
            if (id == 0x1403 && count != 0) {
                func_ov020_021d3e44(player, slot, 0);
                if (~((func_ov020_021ca8b8(player, slot)->unk14 >> 1) & 1) &
                        (func_ov020_021ca8b8(player, slot)->unkC &
                         ~((func_ov020_021ca8b8(player, slot)->unk14 >> 5) & 1))) {
                    UnkDetail detail;

                    detail.bits.unk0_8 = player;
                    detail.bits.unk0 = count;
                    func_ov020_021e04ec(
                            (((unsigned int)player << 31) & 0x80000000) | 0x10200000 | (((u32)slot << 16) & 0x1f0000) | (id & 0xffff),
                            (u16)(func_ov020_021ca8b8(player, slot)->unk0_13 +
                                  func_ov020_021ca8b8(player, slot)->unk0_22 * 2),
                            detail.raw);
                    changed = 1;
                }
            }
        }
    }
    return changed;
}
