typedef unsigned short u16;

extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);

void Ov020_QueueRemoveSlotEffect(int player, int slot, int effect, int all) {
    if (Ov020_SlotHasEffect(player, slot, effect) == 0) {
        return;
    }
    Ov020_QueueCommand((u16)((player ? 0x8000 : 0) | 0x36), (u16)(slot | 0x10), (u16)effect, (u16)all);
}
