typedef unsigned short u16;

extern int func_ov020_021bdd4c(int player, int idx);
extern int func_ov020_021bdbe4(int copy);
extern int Card_IsRitualMonster(int id);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);

void func_ov020_021d53cc(int player, int copy, int flag) {
    int area;

    if (func_ov020_021bdd4c(player, copy) < 0) {
        return;
    }
    area = Card_IsRitualMonster(func_ov020_021bdbe4(copy)) ? 0xc : 0xd;
    Ov020_QueueCommand(0x3e, (u16)(((copy & 0xff) << 6) | ((player & 1) | 0x1c)),
            (u16)((player & 1) | ((area & 0x1f) << 1) | ((flag == 0) << 6)), 0);
}
