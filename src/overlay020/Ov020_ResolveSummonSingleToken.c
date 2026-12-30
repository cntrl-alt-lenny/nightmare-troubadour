#include "game/ov020_card_word.h"
#include "game/ov020_effect.h"

extern int Ov020_CanSpecialSummon(int player);
extern int Ov020_CountFreeMonsterZones(int player);
extern void func_ov020_022410f8(int player, Ov020CardWord *card, int arg2, u32 arg3);

int Ov020_ResolveSummonSingleToken(Ov020Effect *effect) {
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
    func_ov020_022410f8(effect->player, &record, 1, 1);
    return 0;
}
