#include "../game/ov020_summon.h"
#include "../game/ov020_card_word.h"
#include "../game/ov020_effect.h"

extern int Ov020_CanSpecialSummon(int player);
extern int Ov020_CountFreeMonsterZones(int player);

int Ov020_ResolveSummonSingleToken(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    if (Ov020_CanSpecialSummon(effect->player) == 0) {
        return 0;
    }
    if (Ov020_CountFreeMonsterZones(effect->player) == 0) {
        return 0;
    }
    Ov020CardWord record = {0};

    switch (effect->id) {
    case 0x1543:
        record.id = 0x154e;
        break;
    case 0x1600:
        record.id = 0x1639;
        break;
    }
    record.player = effect->player;
    Ov020_StartSpecialSummonAskPosition(effect->player, &record, 1, 1);
    return 0;
}
