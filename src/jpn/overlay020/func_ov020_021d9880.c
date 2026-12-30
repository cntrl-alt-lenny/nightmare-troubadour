typedef unsigned short u16;

extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);

void func_ov020_021d9880(int player, int copy, int flags) {
    Ov020_QueueCommand((u16)((player ? 0x8000 : 0) | 0x32), (u16)(((copy & 0xff) << 8) | 0xd),
            (u16)flags, 0);
}
