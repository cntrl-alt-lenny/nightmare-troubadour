#include "../game/ov020_duel.h"
#include "../game/ov020_player_fields.h"
#include "../game/ov020_queue_moves.h"
#include "../game/ov020_request_values.h"
#include "../game/ov020_turn_view.h"

extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void Ov020_QueueShowTargetCopy(int player, int area, int value);

int func_ov020_02238518(int player, int flag, int count) {
    int index;
    Ov020CardWord *card;
    int indexOnly = count == 0;

    if (gOv020_HandCounts[player & 1].value == 0) {
        return 1;
    }
    switch (data_ov020_0227f9cc.requestState) {
    case 0:
        data_ov020_022803cc.replyValues[1] = count + indexOnly;
        data_ov020_0227f9cc.requestState++;
        return 0;
    case 1:
        if (data_ov020_022803cc.replyValues[1] != 0) {
            index = Ov020_Random(gOv020_HandCounts[player & 1].value);
            Ov020_QueueCommand((player ? 0x8000 : 0) | 0x51, 0, 0, 0);
            card = &gOv020_Duel.players[player & 1].hand[index];
            Ov020_QueueShowTargetCopy(player, 11, card->index * 2 + card->player);
            if (indexOnly) {
                data_ov020_022803cc.replyValues[0] = index;
                data_ov020_0227f9cc.requestState++;
                return 0;
            }
            Ov020_QueueRemoveFromPlayByHandCopy(player, card, flag != 0);
            data_ov020_022803cc.replyValues[1]--;
            return 0;
        }
        data_ov020_0227f9cc.requestState++;
        return 0;
    }
    return 1;
}
