#include "../game/ov020_duel_link.h"

extern struct Ov020Command data_ov020_0227de84;
extern void Ov020_StoreCommandStub(struct Ov020Command *unused0);

void func_ov020_021d1820(u16 command, u16 a, u16 b, u16 c) {
    data_ov020_0227de50.command.p = command;
    data_ov020_0227de50.command.a = a;
    data_ov020_0227de50.command.b = b;
    data_ov020_0227de50.command.c = c;
    data_ov020_0227db50.reply.unk300 |= 0x80;
    data_ov020_0227db50.reply.unk33c = 0;
    Ov020_StoreCommandStub(&data_ov020_0227de84);
}
