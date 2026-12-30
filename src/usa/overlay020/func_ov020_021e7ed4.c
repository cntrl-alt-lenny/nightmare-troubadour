#include "../game/ov020_chain_state.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_player_fields.h"
#include "../game/ov020_player_types.h"
#include "../game/ov020_turn_view.h"

extern int Ov020_CountListableCards(int player, int card, int filter);
extern int Ov020_CountMonsters(int player);
extern int func_ov020_021eaff4(int id, int index);
extern void func_ov020_021b685c(int text, int first, int second, int third, int fourth, u32 flags);
extern void Ov020_RequestCardPromptWithValue(int player, int effectId, int value);
extern void Ov020_QueueLoseLifePointsAsCost(int player, int amount);

int func_ov020_021e7ed4(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    u32 flags;
    int first;

    switch (gOv020_Chain.startState) {
    case 0:
        flags = 4;
        switch (effect->id) {
        case 0x1388:
            if (Ov020_CountFittingSlots(effect) != 0 && gOv020_Duel.players[effect->player & 1].lifePoints > 1000) flags |= 1;
            if (gOv020_Duel.players[effect->player & 1].lifePoints > 1) flags |= 2;
            break;
        case 0x1532:
            if (gOv020_HandCounts[(1 - effect->player) & 1].value != 0) flags |= 1;
            if (gOv020_Duel_DeckCount[(1 - effect->player) & 1].value != 0) flags |= 2;
            break;
        case 0x161e:
            if (Ov020_CountFittingSlots(effect) != 0) flags |= 1;
            if (gOv020_Duel_DeckCount[(1 - effect->player) & 1].value != 0) flags |= 2;
            break;
        case 0x1656:
            if (Ov020_CountFittingSlots(effect) != 0) flags |= 1;
            if (gOv020_Duel_DeckCount[(1 - effect->player) & 1].value != 0) flags |= 2;
            break;
        case 0x1685:
            if (Ov020_CountFittingSlots(effect) != 0) flags |= 1;
            if (gOv020_Duel_DeckCount[(1 - effect->player) & 1].value != 0) flags |= 2;
            break;
        case 0x1686:
            if (gOv020_Duel_DeckCount[effect->player & 1].value != 0) flags |= 1;
            if (Ov020_CountListableCards(effect->player, effect->id, 0xe) != 0) flags |= 2;
            break;
        }
        if (gOv020_PlayerTypes[effect->player] == 1) {
            data_ov020_0227fc6c.dialogResult = 2;
            switch (effect->id) {
            case 0x1532:
            case 0x1686:
                if (flags & 1) {
                    data_ov020_0227fc6c.dialogResult = 0;
                } else if (flags & 2) {
                    data_ov020_0227fc6c.dialogResult = 1;
                }
                break;
            case 0x1388:
                if ((flags & 2) && data_ov020_0227fc6c.turnPlayer == effect->player && data_ov020_0227fc6c.phase <= 3 &&
                    Ov020_CountMonsters(1 - effect->player) == 0) {
                    data_ov020_0227fc6c.dialogResult = 1;
                } else if ((flags & 1) && Ov020_CountFittingSlotsOf(effect, 1 - effect->player) != 0) {
                    data_ov020_0227fc6c.dialogResult = 0;
                }
                break;
            case 0x161e:
            case 0x1685:
                if ((flags & 1) && Ov020_CountFittingSlotsOf(effect, 1 - effect->player) != 0) {
                    data_ov020_0227fc6c.dialogResult = 0;
                } else if (flags & 2) {
                    data_ov020_0227fc6c.dialogResult = 1;
                }
                break;
            case 0x1656:
                if (Ov020_CountFittingSlotsOf(effect, 1 - effect->player) != 0) {
                    data_ov020_0227fc6c.dialogResult = 0;
                }
                break;
            }
        } else {
            first = func_ov020_021eaff4(effect->id, 0);
            func_ov020_021b685c(0x103, first, func_ov020_021eaff4(effect->id, 1), 0x1ac, 0, flags);
        }
        gOv020_Chain.startState++;
        return 0;
    case 1:
        effect->targets[2] = data_ov020_0227fc6c.dialogResult + 1;
        Ov020_RequestCardPromptWithValue(1 - effect->player, effect->id, data_ov020_0227fc6c.dialogResult);
        gOv020_Chain.startState++;
        return 0;
    case 2:
        if (effect->targets[2] == 3) return -1;
        if (effect->id == 0x1388 && effect->targets[2] == 1) {
            Ov020_QueueLoseLifePointsAsCost(effect->player, 1000);
        }
        return 1;
    }
    return 0;
}
