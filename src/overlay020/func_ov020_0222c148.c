#include "game/ov020_chain_state.h"
#include "game/ov020_duel.h"
#include "game/ov020_duel_info.h"
#include "game/ov020_player_fields.h"
#include "game/ov020_turn_view.h"

extern Ov020Effect data_ov020_02280574[];

extern int func_ov020_0222c638(int player, int area);
extern int func_ov020_0222c608(int player, int area);
/* Ov020_GetMonsterActionMask is defined with a u16 card; the original does not narrow
   the ID before either call, so both are declared with int here. */
extern int Ov020_GetMonsterActionMask(int card, int player, int slot);
extern int Ov020_GetSpellTrapActionMask(int card, int player, int slot);
extern int func_ov020_0222cf80(int id, int player, int handIndex);
extern int func_ov020_0222c774(int player, int area, u32 index);
extern int Ov020_GetChainReplyActionMask(void *effect, int player, int area, u32 index);
extern int func_ov020_0223cbec(int player, int copy);

int func_ov020_0222c148(int player, int area, u32 index) {
    int actions;

    if (!data_ov020_0228204c.selectionActive) {
        return 0;
    }
    switch (data_ov020_0228204c.selectionKind) {
    case 1:
        switch (area) {
        case 12:
        case 13:
        case 14:
        case 15:
            actions = func_ov020_0222c638(player, area);
            actions |= func_ov020_0222c608(player, area);
            if (player == gOv020_DuelInfo.localPlayer && area == 13) {
                actions |= 0x1000;
            }
            return actions;
        }
        break;
    case 2:
    case 3:
        switch (area) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            area += index;
            if (!Ov020_GetSlot(player, area)->card.id) {
                return 0;
            }
            return Ov020_GetMonsterActionMask(Ov020_GetSlot(player, area)->card.id, player, area);
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
            area += index;
            if (!Ov020_GetSlot(player, area)->card.id) {
                return 0;
            }
            return Ov020_GetSpellTrapActionMask(Ov020_GetSlot(player, area)->card.id, player, area);
        case 11:
            if (index >= gOv020_HandCounts[player & 1].value) {
                return 0;
            }
            return func_ov020_0222cf80(gOv020_Duel.players[player & 1].hand[index].id, player, index);
        case 12:
        case 13:
        case 14:
        case 15:
            actions = func_ov020_0222c638(player, area);
            actions |= func_ov020_0222c608(player, area);
            if (player == gOv020_DuelInfo.localPlayer && area == 13) {
                actions |= 0x400;
            }
            return actions;
        }
        break;
    case 4:
        return func_ov020_0222c774(player, area, index);
    case 5:
        return Ov020_GetChainReplyActionMask(&data_ov020_02280574[gOv020_Chain.unk590 - 1], player, area, index);
    case 6:
        if (player == gOv020_DuelInfo.localPlayer && area == 11) {
            if (index >= gOv020_HandCounts[player & 1].value) {
                return 0;
            }
            return func_ov020_0223cbec(player, gOv020_Duel.players[player & 1].hand[index].player +
                                                   (gOv020_Duel.players[player & 1].hand[index].index << 1));
        }
        break;
    case 7:
    case 9:
        if (data_ov020_0228204c.filter) {
            if (area == 11 && index >= gOv020_HandCounts[player & 1].value) {
                return 0;
            }
            return data_ov020_0228204c.filter(player, area, index);
        }
        break;
    case 8:
    case 10:
        if (data_ov020_0228204c.slotTest && (int)(area + index) <= 10) {
            if (data_ov020_0228204c.slotTest(gOv020_Chain.effect, player, area + index)) {
                return 0x800;
            }
            data_ov020_0228204c.actionBlockReason = 9;
        }
        break;
    }
    return 0;
}
