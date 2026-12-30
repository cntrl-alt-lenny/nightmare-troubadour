#include "../game/ov020_chain.h"
#include "game/ov020_areas.h"
#include "game/ov020_effect_cards.h"
#include "../game/ov020_player.h"
#include "game/ov020_decision_cards.h"
#include "../game/ov020_effect_steps.h"
#include "../game/ov020_selection.h"

extern u32 Card_GetType(int id);

/* Check the first target, both targets or the activating player's Spell and Trap zones,
 * skipping the source slot in the full scan. */
int Ov020_CanActivateOnThreatToOtherTrap(Ov020Effect *effect, Ov020Effect *previous) {
    int location;
    int player, slot;
    u16 id;
    int i;

    if (previous == 0) {
        return 0;
    }
    if ((previous->player ^ previous->swapPlayer) == effect->player) {
        return 0;
    }
    switch (previous->id) {
    case REAPER_OF_THE_CARDS:
    case TRAP_MASTER:
    case REMOVE_TRAP:
    case MYSTICAL_SPACE_TYPHOON:
    case GUST:
    case DRIVING_SNOW:
    case NOBLEMAN_OF_EXTERMINATION:
    case CRIMSON_NINJA: {
        location = Ov020_GetTargetSlot(previous, 0);
        player = (u8)location;
        slot = (u8)((u16)location >> 8);
        id = Ov020_GetSlot(player, slot)->card.id;
        if (id == 0) {
            return 0;
        }
        if (player == effect->player && slot == effect->slot) {
            return 0;
        }
        return Card_GetType(id) == CARD_TYPE_TRAP;
    }
    case BAIT_DOLL: {
        location = Ov020_GetTargetSlot(previous, 0);
        player = (u8)location;
        slot = (u8)((u16)location >> 8);
        id = Ov020_GetSlot(player, slot)->card.id;
        if (id == 0) {
            return 0;
        }
        if (player == effect->player && slot == effect->slot) {
            return 0;
        }
        if (Card_GetType(id) == CARD_TYPE_TRAP) {
            return 1;
        }
        Ov020_CanPlaySetSlotById(player, slot, id);
        return 0;
    }
    case CARD_ID_11F0: {
        for (i = 0; i < 2; i++) {
            location = Ov020_GetTargetSlot(previous, i);
            player = (u8)location;
            slot = (u8)((u16)location >> 8);
            id = Ov020_GetSlot(player, slot)->card.id;
            if (id != 0 && !(player == effect->player && slot == effect->slot)) {
                if (Card_GetType(id) == CARD_TYPE_TRAP) {
                    return 1;
                }
            }
        }
        return 0;
    }
    case HARPIES_FEATHER_DUSTER:
    case HEAVY_STORM:
    case 0x131c:
    case FINAL_DESTINY: {
        for (i = FIRST_BACK_ROW; i < FIELD_SLOT; i++) {
            id = Ov020_GetSlot(effect->player, i)->card.id;
            if (id != 0 && i != effect->slot) {
                if (Card_GetType(id) == CARD_TYPE_TRAP) {
                    return 1;
                }
            }
        }
        return 0;
    }
    }
    return 0;
}
