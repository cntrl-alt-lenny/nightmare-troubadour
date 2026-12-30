typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4;
    int unk8;
    int unkC;
    u16 unk10;
    u16 pad12;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int func_ov020_021c2d98(int cardId);
extern int func_ov020_021bc208(int player, int slot, int effectId, int kind);
extern int func_ov020_021bce40(int player, int slot, int sourceId);

int func_ov020_021c23cc(int player, int slot) {
    /* The original makes these two calls and ignores their results. */
    func_ov020_021ca8b8(player, slot);
    func_ov020_021ca8b8(player, slot);
    if (((func_ov020_021ca8b8(player, slot)->unk14 >> 21) & 1) == 0) {
        return 0;
    }
    if (Ov020_SlotHasEffect(player, 11, 0x15ff) != 0) {
        return 0;
    }
    if (((func_ov020_021ca8b8(player, slot)->unk14 >> 22) & 1) == 0) {
        if ((~((func_ov020_021ca8b8(player, slot)->unk14 >> 1) & 1) &
             (func_ov020_021ca8b8(player, slot)->unkC &
              ~((func_ov020_021ca8b8(player, slot)->unk14 >> 5) & 1))) != 0) {
            switch (func_ov020_021ca8b8(player, slot)->unk0) {
            case 0x174f:
                if (func_ov020_021c2d98(0x10f4) == 0) {
                    break;
                }
                /* fall through */
            case 0x1411:
            case 0x170a:
            case 0x1723:
                return 0;
            }
        }
        if (func_ov020_021bc208(player, slot, 0x16cb, 4) != 0) {
            return 0;
        }
        if (func_ov020_021bce40(player, slot, 0x1661) != 0) {
            return 0;
        }
        if (Ov020_SlotHasEffect(player, slot, 0x18cb) != 0) {
            return 0;
        }
    }
    return 1;
}
