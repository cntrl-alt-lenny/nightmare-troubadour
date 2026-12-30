/* Ov020_CopyCardWord: copy one card word. */
#include "../game/ov020_duel.h"

void Ov020_CopyCardWord(Ov020CardWord *dst, const Ov020CardWord *src) {
    *dst = *src;
}
