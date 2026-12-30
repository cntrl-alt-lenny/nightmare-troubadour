#include "../game/ov020_card_tables.h"
#include "../game/ov020_effect.h"

const CardEffect *Ov020_FindEffectRecord(Ov020Effect *effect) {
    u32 id = effect->id;
    int low = 0;
    int high;
    const CardEffect *table;

    switch (effect->category) {
    case 0:
        table = gOv020_Category0Effects;
        high = 573;
        break;
    case 1:
        table = gOv020_Category1EffectRecords;
        high = 225;
        break;
    case 2:
        table = gOv020_Category2EffectRecords;
        high = 93;
        break;
    case 3:
        table = gOv020_PlayerStartedEffects;
        high = 106;
        break;
    }
    while (low < high) {
        int mid = (low + high) / 2;
        if (table[mid].card < id) {
            low = mid + 1;
        } else {
            high = mid;
        }
    }
    if (id == table[low].card) {
        return &table[low];
    }
    return 0;
}
