#include "game/ov020_effect.h"
#include "game/ov020_shared.h"

typedef struct {
    unsigned int card;
    int (*resolve)(Ov020Effect *effect, Ov020Effect *previous);
    int (*fitsSlot)(Ov020Effect *effect, int player, int slot);
    void *canActivate;              /* functions that are not called here */
    void *start;
    void *choose;
} CardEffect;

extern Ov020_02280274 data_ov020_02280274;
extern const CardEffect *Ov020_FindEffectRecord(Ov020Effect *effect);

int Ov020_CountFittingSlotsOf(Ov020Effect *effect, int player) {
    int count = 0;
    const CardEffect *record;
    int slot;

    record = Ov020_FindEffectRecord(effect);
    data_ov020_02280274.unk4bc = 0;
    slot = 0;
    if (record != 0 && record->fitsSlot != 0) {
        for (; slot <= 10; slot++) {
            if (record->fitsSlot(effect, player, slot) != 0) {
                count++;
            }
        }
    }
    return count;
}
