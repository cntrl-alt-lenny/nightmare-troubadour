#include "../game/ov020_duel.h"
#include "../game/ov020_request_values.h"
#include "../game/ov020_turn_view.h"

extern int Card_IsMonster(int id);
extern int func_ov020_021c8040(int player);
extern int Ov020_IsSpellTrapSetBlocked(int cardId);
extern int Ov020_CountListableCards(int player, int card, int filter);
extern int Card_HasSameName(int first, int second);
extern int Ov020_SlotHasEffectValue(int player, int slot, int effectId, int value);

int func_ov020_02238268(int player, int area, int index) {
    int eligible;
    int id;

    if (player == data_ov020_0227fc6c.requestPlayer && area == 11) {
        id = gOv020_Duel.players[player & 1].hand[index].id;
        eligible = 0;
        switch (data_ov020_0228066c.replyValues[1]) {
        case 0x132b:
            eligible = 1;
            break;
        case 0x137c:
            eligible = !Card_IsMonster(id) && func_ov020_021c8040(player) &&
                    !Ov020_IsSpellTrapSetBlocked(id);
            break;
        case 0x135b:
        case 0x1579:
            eligible = Ov020_CountListableCards(player, data_ov020_0228066c.replyValues[1], index);
            break;
        case 0x16d3:
            eligible = Card_HasSameName(id, data_ov020_0228066c.requestValues[1]);
            break;
        case 0x1888:
            eligible = Ov020_SlotHasEffectValue(player, 11, 0x12a1,
                    gOv020_Duel.players[player & 1].hand[index].index * 2 +
                    gOv020_Duel.players[player & 1].hand[index].player) == 0;
            break;
        }
        if (eligible != 0) {
            return 0x800;
        }
    }
    return 0;
}
