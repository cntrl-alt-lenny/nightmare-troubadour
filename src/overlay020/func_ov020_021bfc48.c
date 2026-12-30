#include "game/ov020_effect.h"

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} Unk_Card;

extern Unk_Card *Ov020_GetCardWord(int player, int loc, int idx);
extern int func_ov020_021ef4f0(Ov020Effect *effect);

int func_ov020_021bfc48(int player, int slot, int index) {
    Unk_Card *card;
    Ov020Effect effect;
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
