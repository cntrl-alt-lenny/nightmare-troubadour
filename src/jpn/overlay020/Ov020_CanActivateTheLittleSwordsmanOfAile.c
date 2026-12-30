#include "../game/ov020_effect.h"
#include "../game/ov020_field_counts.h"

int Ov020_CanActivateTheLittleSwordsmanOfAile(Ov020Effect *self, Ov020Effect *unusedContext) {
    unsigned int b0 = self->player;
    return Ov020_CountTributableMonstersExcept(
               b0,
               (unsigned short)((unsigned char)b0 |
                                ((unsigned char)self->slot << 8))) > 0;
}
