typedef unsigned char u8;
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

typedef struct {
    u8 pad0[0x9b0];
    int unk9b0;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;

extern int func_ov020_021c4a40(int a, int b, u32 c);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_0222b4fc(u32 player, u32 slot, u32 copy);
extern int func_ov020_021e04ec(u32 packed, int copy, int value);

int func_ov020_022288b0(void) {
    int player;
    int slot;
    int pass;

    for (pass = 0; pass < 2; pass++) {
        player = data_ov020_0228204c.unk9b0 ^ pass;
        for (slot = 0; slot <= 4; slot++) {
            if (func_ov020_021c4a40(player, slot, 0x16bf) != 0 &&
                    func_ov020_021ca8b8(player, slot)->unk8 != 0 &&
                    func_ov020_0222b4fc(player, slot,
                            func_ov020_021ca8b8(player, slot)->player +
                            func_ov020_021ca8b8(player, slot)->index * 2) == 0) {
                if (func_ov020_021e04ec((((unsigned int)player << 31) & 0x80000000) | 0x200000 |
                                                (((u32)slot << 16) & 0x1f0000) | 0x16bf,
                            (u16)(func_ov020_021ca8b8(player, slot)->player +
                                  func_ov020_021ca8b8(player, slot)->index * 2),
                            0) != 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
