typedef unsigned short u16;

extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);

void func_ov020_021dda04(int player, int amount) {
    if (amount == 0) {
        return;
    }
    if (amount > 0xffff) {
        amount = 0xffff;
    }
    Ov020_QueueCommand((u16)((player ? 0x8000 : 0) | 0x24), (u16)amount, 3, 0);
}
