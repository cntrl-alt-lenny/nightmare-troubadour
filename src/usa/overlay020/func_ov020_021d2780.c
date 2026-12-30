typedef unsigned short u16;
typedef unsigned int u32;

extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);

void func_ov020_021d2780(u32 player, u32 copy) {
    u32 side = player & 1;

    Ov020_QueueCommand(0x3e, (u16)(((copy & 0xff) << 6) | (side | 0x1e)), (u16)(side | 0x5c), 0);
}
