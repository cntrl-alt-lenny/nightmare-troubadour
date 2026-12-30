#include "../game/ov020_summon.h"
#include "../game/ov020_card_word.h"
#include "../game/ov020_effect.h"

extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_CanSpecialSummon(int player);
extern u32 Ov020_FindCard(u32 copy);

int Ov020_ResolveTimeMachine(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    SlotDepartureEvent *event;
    int packed;
    int player, area, index;

    if (effect->effectNegated) {
        return 0;
    }
    if (Ov020_CountFreeMonsterZones(effect->player) != 0 && Ov020_CanSpecialSummon(effect->player) != 0) {
        event = &effect->departure;
        packed = Ov020_FindCard(event->copy);
        player = (u8)packed;
        area = (u8)((u16)packed >> 8);
        index = (u16)((u32)packed >> 16);
        if (area == 0xe) {
            func_ov020_0223ed30(event->controller, Ov020_GetCardWord(player, area, index), 1, event->battlePosition, 0x20);
        }
    }
    return 0;
}
