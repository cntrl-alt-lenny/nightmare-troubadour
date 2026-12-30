#include "../game/ov020_duel.h"

/* Compare the whole word, including its flags and copy number. */
int Ov020_CardWordsEqual(Ov020CardWord *a, Ov020CardWord *b) {
    return a->raw == b->raw;
}
