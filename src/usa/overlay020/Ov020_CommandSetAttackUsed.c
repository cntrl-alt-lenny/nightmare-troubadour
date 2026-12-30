#include "game/ov020_areas.h"
#include "../game/ov020_field.h"
#include "../game/ov020_battle.h"
#include "../game/ov020_command.h"
#include "game/card_ids.h"
#include "../game/ov020_attack.h"
#include "../game/ov020_effects.h"
#include "../game/ov020_slot_effects.h"

void Ov020_CommandSetAttackUsed(void) {
    int player, slot, used, cleanup, cardId;

    player = COMMAND_PLAYER;
    slot = COMMAND.a;
    used = COMMAND.b;
    cleanup = COMMAND.c;
    cardId = Ov020_GetSlot(player, slot)->card.id;
    if (used != 0) {
        func_ov020_021be9f8(player, slot);
        switch (cardId) {
        case BLUE_EYES_WHITE_DRAGON_0FA6:
        case BLUE_EYES_WHITE_DRAGON_0FA7:
            if (Ov020_SlotHasEffect(player, PLAYER_EFFECTS, cardId) == 0) {
                func_ov020_021bb6c0(player, PLAYER_EFFECTS, 1, EFFECT_KEY_BLUE_EYES_ATTACK, 0);
            }
            break;
        case RED_EYES_B_DRAGON:
            if (Ov020_SlotHasEffect(player, PLAYER_EFFECTS, cardId) == 0) {
                func_ov020_021bb6c0(player, PLAYER_EFFECTS, 1, cardId, 0);
            }
            break;
        }
        if (cleanup != 0) {
            func_ov020_021bb24c();
        }
    } else {
        Ov020_GetSlot(player, slot)->flags &= ~SLOT_ATTACK_USED;
    }
    COMMAND_QUEUE.active = 0;
}
