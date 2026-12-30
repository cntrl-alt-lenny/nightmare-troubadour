#include "../game/ov020_duel.h"

extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);

void Ov020_QueueShowTargetAtDeckTop(int player) {
    int flag = player ? 0x8000 : 0;
    Ov020Player *row = &gOv020_Duel.players[player & 1];

    Ov020_QueueCommand((u16)(flag | 0x28), 0xd,
            (u16)(row->deck[0].index * 2 + row->deck[0].player), 1);
}
