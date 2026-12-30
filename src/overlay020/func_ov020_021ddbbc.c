typedef unsigned short u16;

extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);

void func_ov020_021ddbbc(int player, int area, u16 cardId, int index) {
    Ov020_QueueCommand((u16)((player ? 0x8000 : 0) | 0x2d), cardId,
            (u16)((area & 0xff) | ((index & 0xff) << 8)), 0);
}
