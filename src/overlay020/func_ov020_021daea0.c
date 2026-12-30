typedef unsigned short u16;

extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);

void func_ov020_021daea0(int player, int copy) {
    Ov020_QueueCommand((u16)((player ? 0x8000 : 0) | 0x4f), (u16)copy, 0, 0);
}
