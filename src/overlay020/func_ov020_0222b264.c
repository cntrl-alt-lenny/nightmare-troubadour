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

extern Unk_021ca8b8 *Ov020_GetSlot(int player, int slot);
extern void func_ov020_021ddc08(int player, u16 a, int b);
extern int func_ov020_021bdaa4(int player, int slot);
extern void Ov020_QueueIncrementOrResetSlotCounter(int player, int slot, int value);
extern int func_ov020_021c6c50(int player, int slot);
extern int Ov020_GetSlotLinkKind(int player, int slot, int sourcePlayer, int sourceSlot);
extern void Ov020_QueueAddSlotEffect(int player, int slot, u16 effectKey, int kind, u16 value);

void func_ov020_0222b264(int player, int slot, int skip) {
    int side, targetSlot, source;

    if (((Ov020_GetSlot(player, slot)->unk14 >> 4) & 1) == 0) {
        return;
    }
    if (func_ov020_021bdaa4(player, slot) >= 4) {
        return;
    }
    Ov020_QueueIncrementOrResetSlotCounter(player, slot, 1);
    if (skip != 0) {
        return;
    }
    if (((Ov020_GetSlot(player, slot)->unk14 >> 5) & 1) != 0) {
        return;
    }
    func_ov020_021ddc08(player, Ov020_GetSlot(player, slot)->unk0, slot);
    source = (u8)player | ((u8)slot << 8);
    for (side = 0; side < 2; side++) {
        for (targetSlot = 0; targetSlot < 5; targetSlot++) {
            if (Ov020_GetSlot(side, targetSlot)->unk0 != 0 &&
                    Ov020_GetSlot(side, targetSlot)->unkC != 0 &&
                    func_ov020_021c6c50(side, targetSlot) == 2 &&
                    Ov020_GetSlotLinkKind(side, targetSlot, player, slot) != 0) {
                Ov020_QueueAddSlotEffect(side, targetSlot, source, 7, 0);
            }
        }
    }
}
