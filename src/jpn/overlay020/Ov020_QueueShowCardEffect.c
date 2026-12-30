typedef unsigned short u16;

extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);

void Ov020_QueueShowCardEffect(int player, u16 cardId) {
    Ov020_QueueCommand((u16)((player ? 0x8000 : 0) | 0x2e), cardId, 1, 0);
}
