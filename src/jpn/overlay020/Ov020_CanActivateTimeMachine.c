#include "../game/ov020_card_word.h"
#include "../game/ov020_chain_state.h"
#include "../game/ov020_event_detail.h"

extern int Ov020_CanSpecialSummon(int player);
extern u32 Ov020_FindCard(u32 copy);
extern int Ov020_FindFreeMonsterZone(int player);
extern int Card_IsMonster(int id);
extern int Ov020_CanSpecialSummonFromGrave(int player, int gravePlayer, int graveIndex);
extern int Card_IsToon(int id);
extern int Card_IsSpecialSummonOnly(int card);
extern int Ov020_HasFaceUpToonWorld(int arg);

int Ov020_CanActivateTimeMachine(Ov020Effect *effect, Ov020Effect *unusedContext) {
    int count = 0;
    u32 i;
    u32 location;
    u8 player, area;
    u16 index;
    Ov020CardWord *card;

    if (effect->event != 22) {
        return count;
    }
    if (Ov020_CanSpecialSummon(effect->player) == 0) {
        return count;
    }
    for (i = 0; i < gOv020_Chain.eventCount; i++) {
        if (gOv020_Chain.events[i] == 22 &&
            gOv020_Chain_EventDetails[i].departure.battleLoss &&
            gOv020_Chain_EventDetails[i].departure.countsAsDestroyed &&
            gOv020_Chain_EventDetails[i].departure.destination == 14) {
            count++;
        }
    }
    if (count == 1) {
        SlotDepartureEvent *departure = &effect->departure;

        if (departure->battleLoss && departure->countsAsDestroyed &&
            departure->destination == 14) {
            location = Ov020_FindCard(departure->copy);
            player = location;
            area = (u16)location >> 8;
            index = location >> 16;
            if (Ov020_FindFreeMonsterZone(departure->controller) < 0) {
                return 0;
            }
            if (area == 14) {
                card = Ov020_GetCardWord(player, area, index);
                if (Card_IsMonster(card->id) &&
                    Ov020_CanSpecialSummonFromGrave(effect->player, player, index)) {
                    if (!Card_IsToon(card->id) || !Card_IsSpecialSummonOnly(card->id) ||
                        Ov020_HasFaceUpToonWorld(effect->player)) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}
