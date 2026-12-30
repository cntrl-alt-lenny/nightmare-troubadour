typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u16 unk10;
    u16 pad12;
    u32 unk14;
} Unk_021ca8b8;

extern int Ov020_GetEquippedSlot(int player, int slot);
extern void Ov020_QueueIncrementOrResetSlotCounter(int player, int slot, int value);
extern int func_ov020_021bdaa4(int player, int slot);
extern void Ov020_QueueRemoveSlotLinkBySource(int player, int slot, int source, int all);
extern Unk_021ca8b8 *Ov020_GetSlot(int player, int slot);
extern void func_ov020_021ddc08(int player, u16 a, int b);
extern int Ov020_DestroySlotBySourceId(int player, int slot, int opposing, int sourceCardId);

void func_ov020_022294b0(int player, int slot, int skip) {
    int target = Ov020_GetEquippedSlot(player, slot);
    int targetPlayer;
    int targetSlot;

    if (target == 0xffff) {
        return;
    }
    targetPlayer = (u8)target;
    targetSlot = (u8)((u16)target >> 8);
    Ov020_QueueIncrementOrResetSlotCounter(player, slot, 1);
    if (func_ov020_021bdaa4(player, slot) + 1 < 3) {
        return;
    }
    Ov020_QueueRemoveSlotLinkBySource(targetPlayer, targetSlot, (u16)((u8)player | ((u8)slot << 8)), 1);
    if (skip != 0) {
        return;
    }
    if (((Ov020_GetSlot(player, slot)->unk14 >> 5) & 1) != 0) {
        return;
    }
    func_ov020_021ddc08(player, Ov020_GetSlot(player, slot)->unk0, slot);
    Ov020_DestroySlotBySourceId(targetPlayer, targetSlot, targetPlayer != player,
            Ov020_GetSlot(player, slot)->unk0);
}
