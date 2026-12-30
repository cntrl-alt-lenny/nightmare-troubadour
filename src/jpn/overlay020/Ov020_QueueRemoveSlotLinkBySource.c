typedef unsigned char u8;
typedef unsigned short u16;

extern int Ov020_GetSlotLinkKind(int player, int slot, int sourcePlayer, int sourceSlot);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);

void Ov020_QueueRemoveSlotLinkBySource(int player, int slot, int source, int all) {
    if (Ov020_GetSlotLinkKind(player, slot, (u8)source, (u8)((u16)source >> 8)) == 0) {
        return;
    }
    Ov020_QueueCommand((u16)((player ? 0x8000 : 0) | 0x36), (u16)(slot | 0xa0), (u16)source, (u16)all);
}
