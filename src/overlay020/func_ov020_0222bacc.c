#include "game/ov020_card_tables.h"
#include "game/ov020_effect.h"

typedef int (*Ov020SlotTest)(Ov020Effect *effect, int player, int slot);

extern const CardEffect *Ov020_FindEffectRecord(Ov020Effect *effect);
extern int func_ov020_0222ba00(Ov020Effect *effect, Ov020SlotTest test);

int func_ov020_0222bacc(Ov020Effect *effect) {
    const CardEffect *record = Ov020_FindEffectRecord(effect);

    if (record != 0 && record->fitsSlot != 0) {
        return func_ov020_0222ba00(effect, record->fitsSlot);
    }
    return -1;
}
