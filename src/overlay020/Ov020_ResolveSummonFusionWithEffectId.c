#include "game/ov020_card_word.h"
#include "game/ov020_effect.h"
#include "game/ov020_shared.h"

extern Ov020_02280274 data_ov020_02280274;

extern int Ov020_CanSpecialSummon(int player);
extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_CountListableCards(int player, int card, int filter);
extern void func_ov020_021b8a00(int player, int text);
extern void func_ov020_021b9ef0(int player, int mode, int card, int filter);
extern int Ov020_FindFreeMonsterZone(int player);
extern Ov020CardWord *Ov020_GetChosenListCard(void);
extern void func_ov020_022410f8(int player, Ov020CardWord *card, int arg2, u32 arg3);
extern void Ov020_QueueAddSlotEffect(int player, int slot, u16 effectKey, int kind, u16 value);

int Ov020_ResolveSummonFusionWithEffectId(Ov020Effect *effect) {
    if (effect->effectNegated) {
        return 0;
    }
    switch (data_ov020_02280274.resolveResult) {
    case 0x80:
        if (Ov020_CanSpecialSummon(effect->player) == 0) {
            return 0;
        }
        if (Ov020_CountFreeMonsterZones(effect->player) == 0) {
            return 0;
        }
        if (Ov020_CountListableCards(effect->player, effect->id, 0) == 0) {
            return 0;
        }
        func_ov020_021b8a00(effect->player, 0x1a);
        return 0x7f;
    case 0x7f:
        func_ov020_021b9ef0(effect->player, 6, effect->id, 0);
        return 0x7e;
    case 0x7e:
        data_ov020_02280274.targetIndex = Ov020_FindFreeMonsterZone(effect->player);
        func_ov020_022410f8(effect->player, Ov020_GetChosenListCard(), 1, 0);
        return 0x7d;
    case 0x7d:
        Ov020_QueueAddSlotEffect(effect->player, data_ov020_02280274.targetIndex, effect->id, 2, 0);
        return 0;
    }
    return 0;
}
