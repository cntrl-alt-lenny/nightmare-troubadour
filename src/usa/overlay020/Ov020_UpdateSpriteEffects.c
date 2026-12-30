#include "../game/ov020_board.h"
#include "../game/script_player.h"

struct Script;

void Ov020_UpdateSpriteEffects(Ov020SpriteEffect *slot) {
    int i;
    for (i = 0; i < SPRITE_EFFECT_SLOTS; i++, slot++) {
        if (slot->script != 0) {
            if (Script_IsOpen(slot->script) == 0) {
                slot->script = 0;
                slot->effectId = 0;
            }
        }
    }
}
