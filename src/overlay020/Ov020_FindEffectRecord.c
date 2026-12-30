typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 11;
    u16 category : 2;
    u16 unk2_14 : 2;
} Ov020Effect;

typedef struct {
    u32 card;
    int (*resolve)(Ov020Effect *effect, Ov020Effect *previous);
    int (*fitsSlot)(Ov020Effect *effect, int player, int slot);
    int (*canActivate)(Ov020Effect *effect, Ov020Effect *context);
    void *start;                    /* functions that are not called here */
    void *choose;
} CardEffect;

extern const CardEffect gOv020_Category0Effects[];
extern const CardEffect gOv020_Category1EffectRecords[];
extern const CardEffect gOv020_Category2EffectRecords[];
extern const CardEffect gOv020_PlayerStartedEffects[];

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
