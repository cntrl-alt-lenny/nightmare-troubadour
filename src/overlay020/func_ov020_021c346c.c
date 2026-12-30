typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern int Ov020_CountActiveCards(int id);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021c3768(int player, int slotPlayer, int slot);
extern int func_ov020_021c3540(int player, int cardId, int slotPlayer, int slot);

int func_ov020_021c346c(int player, int cardId, int exceptPosition) {
    int slotPlayer;
    int slot;
    int count = 0;

    if (Ov020_CountActiveCards(0x13f2) > 0) {
        return 0;
    }
    for (slotPlayer = 0; slotPlayer < 2; slotPlayer++) {
        for (slot = 0; slot < 5; slot++) {
            if (func_ov020_021ca8b8(slotPlayer, slot)->unk0 != 0 &&
                    exceptPosition != (u16)((u8)slotPlayer | ((u8)slot << 8)) &&
                    func_ov020_021c3768(player, slotPlayer, slot) != 0) {
                count += func_ov020_021c3540(player, cardId, slotPlayer, slot) + 1;
            }
        }
    }
    return count;
}
