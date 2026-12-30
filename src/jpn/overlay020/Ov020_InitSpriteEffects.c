#include "../game/ov020_board.h"

void Ov020_InitSpriteEffects(Ov020SpriteEffects *effects) {
    int i;
    Ov020SpriteEffect *slot = effects->slots;
    for (i = 0; i < SPRITE_EFFECT_SLOTS; i++) {
        slot->script = 0;
        slot->effectId = 0;
        slot++;
    }
    effects->unk80 = 0;
}
