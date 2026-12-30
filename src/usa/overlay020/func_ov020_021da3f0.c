typedef unsigned short u16;

extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);

void func_ov020_021da3f0(int player, int a) {
    Ov020_QueueCommand((u16)((player ? 0x8000 : 0) | 0x54), (u16)a, 1, 0);
}
