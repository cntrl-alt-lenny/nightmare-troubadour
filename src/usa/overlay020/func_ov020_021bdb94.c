#include "../game/ov020_card_word.h"
#include "../game/ov020_effect.h"

extern int func_ov020_021ed3e8(Ov020Effect *effect);

int func_ov020_021bdb94(int player, int slot, int index) {
    Ov020CardWord *card;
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
    return func_ov020_021ed3e8(&effect);
}
