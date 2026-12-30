typedef unsigned short u16;

extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);

void func_ov020_021d45b4(int player, int slot, int value) {
    Ov020_QueueCommand((u16)((player ? 0x8000 : 0) | 0x28), (u16)slot, (u16)value, 0);
}
