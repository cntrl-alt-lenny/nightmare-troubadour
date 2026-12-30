#include "game/ov020_card_tables.h"
#include "game/ov020_effect.h"
#include "game/ov020_shared.h"

extern Ov020_02280274 data_ov020_02280274;
extern const CardEffect *Ov020_FindEffectRecord(Ov020Effect *effect);

int Ov020_EffectStillFitsSlot(Ov020Effect *effect, int player, int slot) {
    const CardEffect *record = Ov020_FindEffectRecord(effect);
    int fits = 1;

    if (record != 0 && record->fitsSlot != 0) {
        data_ov020_02280274.unk4bc = 1;
        fits = record->fitsSlot(effect, player, slot);
    }
    data_ov020_02280274.unk4bc = 0;
    return fits;
}
