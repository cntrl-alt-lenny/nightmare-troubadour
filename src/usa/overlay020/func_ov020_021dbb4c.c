typedef unsigned short u16;

extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);

void func_ov020_021dbb4c(int player, u16 a, int b) {
    Ov020_QueueCommand((u16)((player ? 0x8000 : 0) | 0x2d), a, (u16)b, 0);
}
