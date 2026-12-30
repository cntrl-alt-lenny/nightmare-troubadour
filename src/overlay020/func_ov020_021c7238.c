typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 unk4;
    int unk8;
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern const short data_ov020_022765a8[7][8];
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern void func_ov020_021c73f0(int player, int slot, int *stats);
extern int func_ov020_021c4a40(int a, int b, u32 c);

int func_ov020_021c7238(int player, int slot, int otherPlayer, int otherSlot) {
    int stats[7];
    u32 i;
    int j;
    int mask;

    if (otherSlot < 5 && func_ov020_021ca8b8(otherPlayer, otherSlot)->unkC != 0 &&
        slot < 5 && func_ov020_021ca8b8(player, slot)->unkC != 0) {
        func_ov020_021c73f0(player, slot, stats);
        switch (stats[1]) {
        case 0xd:
            if (player == otherPlayer &&
                func_ov020_021c4a40(otherPlayer, otherSlot, 0x13a0) != 0 &&
                func_ov020_021ca8b8(otherPlayer, otherSlot)->unk8 != 0) {
                return 1;
            }
            break;
        case 0xf:
            if (player == otherPlayer &&
                func_ov020_021c4a40(otherPlayer, otherSlot, 0x1399) != 0) {
                return 1;
            }
            break;
        }
        if (stats[2] != 0 && stats[2] < 7) {
            mask = 1 << stats[2];
            if (func_ov020_021c4a40(player, slot, 0x18c7) != 0) {
                mask |= 0x78;
            }
            for (i = 0; i < 7; i++) {
                if (func_ov020_021c4a40(otherPlayer, otherSlot, data_ov020_022765a8[i][0]) != 0) {
                    for (j = 1; j < 7; j++) {
                        if ((mask & (1 << j)) && data_ov020_022765a8[i][j] != 0) {
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}
