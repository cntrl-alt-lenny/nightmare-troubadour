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
extern Unk_021ca8b8 *Ov020_GetSlot(int player, int slot);
extern void Ov020_ComputeCardStats(int player, int slot, int *stats);
extern int Ov020_IsCardActiveAt(int a, int b, u32 c);

int func_ov020_021c7238(int player, int slot, int otherPlayer, int otherSlot) {
    int stats[7];
    u32 i;
    int j;
    int mask;

    if (otherSlot < 5 && Ov020_GetSlot(otherPlayer, otherSlot)->unkC != 0 &&
        slot < 5 && Ov020_GetSlot(player, slot)->unkC != 0) {
        Ov020_ComputeCardStats(player, slot, stats);
        switch (stats[1]) {
        case 0xd:
            if (player == otherPlayer &&
                Ov020_IsCardActiveAt(otherPlayer, otherSlot, 0x13a0) != 0 &&
                Ov020_GetSlot(otherPlayer, otherSlot)->unk8 != 0) {
                return 1;
            }
            break;
        case 0xf:
            if (player == otherPlayer &&
                Ov020_IsCardActiveAt(otherPlayer, otherSlot, 0x1399) != 0) {
                return 1;
            }
            break;
        }
        if (stats[2] != 0 && stats[2] < 7) {
            mask = 1 << stats[2];
            if (Ov020_IsCardActiveAt(player, slot, 0x18c7) != 0) {
                mask |= 0x78;
            }
            for (i = 0; i < 7; i++) {
                if (Ov020_IsCardActiveAt(otherPlayer, otherSlot, data_ov020_022765a8[i][0]) != 0) {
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
