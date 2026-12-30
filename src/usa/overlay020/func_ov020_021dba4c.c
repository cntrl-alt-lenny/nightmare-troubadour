typedef unsigned short u16;

extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);

void func_ov020_021dba4c(int player, u16 cardId) {
    Ov020_QueueCommand((u16)((player ? 0x8000 : 0) | 0x2a), cardId, 1, 0);
}
