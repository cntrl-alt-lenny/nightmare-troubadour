typedef unsigned short u16;

extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);

void Ov020_QueueShowActiveCardEffects(int player, u16 cardId) {
    if (player < 0) {
        Ov020_QueueCommand(0x2f, cardId, 1, 0);
        return;
    }
    Ov020_QueueCommand((u16)((player ? 0x8000 : 0) | 0x2f), cardId, 0, 0);
}
