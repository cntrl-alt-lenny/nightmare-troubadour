#include "game/ov020_card_tables.h"
#include "game/ov020_effect.h"
#include "game/ov020_shared.h"

extern Ov020_02280274 data_ov020_02280274;
extern const CardEffect *Ov020_FindEffectRecord(Ov020Effect *effect);

int Ov020_EffectFitsSlot(Ov020Effect *effect, int player, int slot) {
    const CardEffect *record = Ov020_FindEffectRecord(effect);

    if (record != 0 && record->fitsSlot != 0) {
        data_ov020_02280274.unk4bc = 0;
        return record->fitsSlot(effect, player, slot);
    }
    return 1;
}
