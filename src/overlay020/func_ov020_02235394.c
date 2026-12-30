typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_CountActiveCards(int id);
extern int Card_IsSpirit(int id);
extern int func_ov020_021e04ec(u32 packed, int copy, int value);

int func_ov020_02235394(int turnPlayer) {
    int side;

    if (Ov020_CountActiveCards(0x150e) != 0) {
        return 1;
    }
    for (side = 0; side < 2; side++) {
        int player = turnPlayer ^ side;
        int slot;

        for (slot = 0; slot <= 4; slot++) {
            int id = func_ov020_021ca8b8(player, slot)->id;

            if (Card_IsSpirit(id) != 0) {
                if (((func_ov020_021ca8b8(player, slot)->unk14 >> 16) & 1) ||
                    ((func_ov020_021ca8b8(player, slot)->unk14 >> 18) & 1)) {
                    if (~((func_ov020_021ca8b8(player, slot)->unk14 >> 1) & 1) &
                        (func_ov020_021ca8b8(player, slot)->unkC &
                         ~((func_ov020_021ca8b8(player, slot)->unk14 >> 5) & 1))) {
                        func_ov020_021e04ec((((unsigned int)player << 31) & 0x80000000) | 0xa200000 | ((slot << 16) & 0x1f0000) | (id & 0xffff),
                                (u16)(func_ov020_021ca8b8(player, slot)->index * 2 + func_ov020_021ca8b8(player, slot)->player), 0);
                        return 0;
                    }
                }
            }
        }
    }
    return 1;
}
