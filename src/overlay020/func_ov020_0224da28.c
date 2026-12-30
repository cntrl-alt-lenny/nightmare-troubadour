typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *Ov020_GetSlot(int player, int slot);
extern int Ov020_CanActivateSlotAgainstEffect(int player, int slotPlayer, int slot, void *other);

int func_ov020_0224da28(int player, int targetId) {
    int i;

    for (i = 5; i < 10; i++) {
        if (Ov020_GetSlot(player, i)->unk0 != 0 &&
            Ov020_GetSlot(player, i)->unk0 == targetId) {
            if (Ov020_CanActivateSlotAgainstEffect(player, player, i, 0) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
