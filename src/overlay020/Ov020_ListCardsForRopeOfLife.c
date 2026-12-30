#include "game/ov020_areas.h"
#include "game/ov020_field.h"
#include "game/ov020_chain.h"
#include "game/ov020_list_actions.h"
#include "game/ov020_event_detail.h"
#include "game/ov020_battle.h"
#include "game/card_text.h"
#include "game/ov020_card_search.h"
#include "game/ov020_summon_rules.h"

#define EVENTS_OFFSET 0x4d0             /* of Ov020Chain.events */

/* List the revivable monsters that a recorded destruction sent to this player's Graveyard. */
void Ov020_ListCardsForRopeOfLife(int player, int unusedCard, int unusedArg) {
    u32 i = 0;
    u8 *cursor;
    Ov020EventDetail *event;
    Ov020Player *owner;

    if (EFFECTS.eventCount <= i) {
        return;
    }
    owner = &DUEL.players[player & 1];
    /* EFFECTS.events[i], with the offset added at each read as in the original. */
    cursor = (u8 *)&EFFECTS;
    event = gOv020_Chain_EventDetails;
    do {
        if (cursor[EVENTS_OFFSET] == EVENT_DESTROYED && event->departure.battleLoss != 0 &&
                event->departure.countsAsDestroyed != 0 && event->departure.destination == GRAVE) {
            int graveIndex = Ov020_FindInGrave(player, event->departure.copy);

            if (graveIndex >= 0 &&
                    Card_IsMonster(owner->grave[graveIndex].id) != 0 &&
                    Ov020_CanSpecialSummonFromGrave(player, player, graveIndex) != 0) {
                Ov020_AddToCardList(player, GRAVE, graveIndex);
            }
        }
        i++;
        cursor++;
        event++;
    } while (i < EFFECTS.eventCount);
}
