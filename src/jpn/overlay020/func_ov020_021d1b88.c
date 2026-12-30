typedef unsigned short u16;

extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);

void func_ov020_021d1b88(int player, int slot, int amount) {
    Ov020_QueueCommand((u16)((player ? 0x8000 : 0) | 0x39), (u16)slot, (u16)amount, 1);
}
