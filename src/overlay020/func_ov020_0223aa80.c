#include "game/ov020_duel.h"
#include "game/ov020_player_fields.h"
#include "game/ov020_turn_view.h"

typedef struct {
    u8 pad0[0x6e];
    u16 unk6e;
} Unk_02282a4c;

extern Unk_02282a4c data_ov020_02282a4c;
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void Ov020_QueueShowTargetCopy(int player, int area, int value);
extern void Ov020_DiscardHandCard(int player, int handIndex, int opposing);

int func_ov020_0223aa80(int player, int opposing, int count) {
    int index;

    if (gOv020_HandCounts[player & 1].value == 0) {
        return 1;
    }
    if (data_ov020_0228204c.requestState == 0) {
        data_ov020_02282a4c.unk6e = count;
        data_ov020_0228204c.requestState++;
        return 0;
    }
    if (data_ov020_02282a4c.unk6e != 0) {
        index = Ov020_Random(gOv020_HandCounts[player & 1].value);
        Ov020_QueueCommand((player ? 0x8000 : 0) | 0x51, 0, 0, 0);
        Ov020_QueueShowTargetCopy(player, 0xb,
                gOv020_Duel.players[player & 1].hand[index].player +
                        gOv020_Duel.players[player & 1].hand[index].index * 2);
        Ov020_DiscardHandCard(player, index, opposing);
        data_ov020_02282a4c.unk6e--;
        return 0;
    }
    return 1;
}
