typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0x9b0];
    int unk9B0;
} Unk_0228204c;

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
} Unk_021ca8b8;

extern Unk_0228204c data_ov020_0228204c;

extern int func_ov020_021c4a40(int a, int b, u32 c);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021e04ec(u32 packed, int copy, int value);

void func_ov020_0222af74(int summonPlayer, int summonSlot) {
    int pass;
    int player;
    int slot;

    for (pass = 0; pass < 2; pass++) {
        player = data_ov020_0228204c.unk9B0 ^ pass;
        for (slot = 0; slot < 5; slot++) {
            if ((player != summonPlayer || slot != summonSlot)
                    && func_ov020_021c4a40(player, slot, 0x104c) != 0) {
                func_ov020_021e04ec((((unsigned int)player << 31) & 0x80000000) | 0x200000
                                            | (((u32)slot << 16) & 0x1f0000) | 0x104c,
                        (u16)(func_ov020_021ca8b8(player, slot)->player
                                + (func_ov020_021ca8b8(player, slot)->index << 1)),
                        0);
            }
        }
    }
}
