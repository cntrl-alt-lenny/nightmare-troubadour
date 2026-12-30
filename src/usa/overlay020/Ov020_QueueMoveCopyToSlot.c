typedef unsigned char u8;
typedef unsigned short u16;

extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);

void Ov020_QueueMoveCopyToSlot(int sourcePlayer, int area, int copy, int targetPlayer, int slot,
        int faceUp, int battlePosition) {
    Ov020_QueueCommand(0x40,
            (u16)((sourcePlayer & 1) | ((area & 0x1f) << 1) | ((copy & 0xff) << 6)),
            (u16)((targetPlayer & 1) | ((slot & 0x1f) << 1)),
            (u16)((u8)faceUp | ((u8)battlePosition << 8)));
}
