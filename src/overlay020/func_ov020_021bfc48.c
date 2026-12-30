#include "game/ov020_shared.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 swapPlayer : 1;
    u16 startOK : 1;
    u16 unk4_0 : 5;
    u16 copy : 8;
    u16 targetCount : 3;
    u16 unk6;
    u32 unk8[4];
} Ov020EffectView;

extern Ov020_021bd4e8 *Ov020_GetCardWord(int player, int loc, int idx);
extern int func_ov020_021ef4f0(Ov020EffectView *effect);

int func_ov020_021bfc48(int player, int slot, int index) {
    Ov020_021bd4e8 *card;
    Ov020EffectView effect;
    int *words;

    if (slot <= 4) {
        return 0;
    }
    card = Ov020_GetCardWord(player, slot, index);
    words = (int *)&effect;
    words[0] = 0;
    words[1] = 0;
    words[2] = 0;
    words[3] = 0;
    words[4] = 0;
    words[5] = 0;
    effect.player = player;
    effect.slot = slot;
    effect.id = card->id;
    effect.copy = card->player + (card->index << 1);
    effect.category = 0;
    return func_ov020_021ef4f0(&effect);
}
