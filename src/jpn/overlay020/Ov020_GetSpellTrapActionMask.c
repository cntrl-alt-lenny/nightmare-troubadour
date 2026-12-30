#include "../game/ov020_turn_view.h"
#include "game/ov020_areas.h"
#include "game/card_ids.h"
#include "../game/ov020_field.h"
#include "../game/ov020_player.h"
#include "game/ov020_effect_cards.h"
#include "../game/ov020_turn.h"
#include "../game/ov020_chain.h"
#include "../game/card_text.h"
#include "../game/ov020_selection.h"
#include "../game/ov020_slot_effects.h"
#include "../game/ov020_slot_stats.h"

enum { ICON_EQUIP = 3, ICON_QUICK_PLAY = 5 };

extern u32 Card_GetType(int id);
extern unsigned int Card_GetIcon(int id);
extern int Card_IsUsableByEitherPlayer(int id);

/* What the local player can do with a Spell or Trap on the field: activate it or nothing. On the other
 * player's side only the face-up cards that both players may use count. */
int Ov020_GetSpellTrapActionMask(int cardId, int player, int slot) {
    Ov020Slot *entry = Ov020_GetSlot(player, slot);
    int actions = 0;

    if (Ov020_IsSlotProhibited(player, slot)) {
        if (player == DUEL_INFO.localPlayer) {
            data_ov020_0227f9cc.actionBlockReason = 0x10;
        }
        return 0;
    }
    if (player == (DUEL_INFO.localPlayer ^ 1)) {
        if (Card_IsMonster(cardId) == 0 && entry->faceUp && Card_IsUsableByEitherPlayer(cardId)) {
            Ov020Effect effect = {0};
            effect.id = cardId;
            effect.player = (u16)player;
            effect.swapPlayer = 1;
            effect.slot = (u16)slot;
            effect.event = 0;
            effect.category = 3;
            effect.copy = (u16)COPY(Ov020_GetSlot(player, slot)->card);
            data_ov020_0227f9cc.actionBlockReason = 4;
            if (Ov020_CanUseFaceUpEffect(&effect, 0)) {
                actions |= 1 << ACTION_ACTIVATE;
            }
        }
        return actions;
    }
    if (entry->faceUp == 0) {
        switch (Card_GetType(cardId)) {
        case CARD_TYPE_SPELL: {
            int canActivateNow = 0;
            int phase;
            data_ov020_0227f9cc.actionBlockReason = 4;
            if (Card_GetIcon(cardId) == ICON_QUICK_PLAY) {
                canActivateNow = 1;
            }
            phase = data_ov020_0227f9cc.phase;
            if (phase == MAIN_PHASE_1 || phase == MAIN_PHASE_2) {
                if (data_ov020_0227f9cc.turnPlayer == DUEL_INFO.localPlayer) {
                    canActivateNow = 1;
                }
            }
            if (phase == STANDBY_PHASE && cardId == CURSE_OF_FIEND) {
                canActivateNow = 1;
            }
            if (canActivateNow) {
                if (Card_GetIcon(cardId) == ICON_EQUIP) {
                    data_ov020_0227f9cc.actionBlockReason = 10;
                }
                if (Ov020_CanPlaySetSlotById(player, slot, cardId)) {
                    actions |= 1 << ACTION_ACTIVATE;
                }
            } else if (phase == BATTLE_PHASE) {
                data_ov020_0227f9cc.actionBlockReason = 5;
            }
            break;
        }
        case CARD_TYPE_TRAP:
            data_ov020_0227f9cc.actionBlockReason = 4;
            if (Ov020_CanPlaySetSlotById(player, slot, cardId)) {
                actions |= 1 << ACTION_ACTIVATE;
            }
            break;
        }
    } else {
        if (Ov020_HasPlayerStartedEffect(cardId)) {
            data_ov020_0227f9cc.actionBlockReason = 4;
            if (func_ov020_021ecf08(player, slot, cardId)) {
                actions |= 1 << ACTION_ACTIVATE;
            }
        }
    }
    if (Card_IsMonster(cardId) == 0) {
        /* The effect is always kept on player 0 and holds for both. */
        if (Ov020_SlotHasEffect(0, PLAYER_EFFECTS, COLD_WAVE)) {
            actions &= ~(1 << ACTION_ACTIVATE);
        }
    }
    return actions;
}
