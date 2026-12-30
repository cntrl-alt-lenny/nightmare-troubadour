#include "../game/ov020_duel.h"

void Ov020_SwapCardWords(Ov020CardWord *a, Ov020CardWord *b) {
    Ov020CardWord temp = *a;
    *a = *b;
    *b = temp;
}
