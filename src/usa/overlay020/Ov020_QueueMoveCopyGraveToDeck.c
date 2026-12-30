typedef unsigned short u16;

extern int Ov020_FindInGrave(int player, int idx);
extern int Ov020_GetCopyCardId(int copy);
extern int Card_IsFusion(int id);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);

void Ov020_QueueMoveCopyGraveToDeck(int player, int copy, int flag) {
    int area;

    if (Ov020_FindInGrave(player, copy) < 0) {
        return;
    }
    area = Card_IsFusion(Ov020_GetCopyCardId(copy)) ? 0xc : 0xd;
    Ov020_QueueCommand(0x3e, (u16)(((copy & 0xff) << 6) | ((player & 1) | 0x1c)),
            (u16)((player & 1) | ((area & 0x1f) << 1) | ((flag == 0) << 6)), 0);
}
