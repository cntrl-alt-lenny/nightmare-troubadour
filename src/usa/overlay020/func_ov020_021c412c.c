#include "../game/ov020_duel.h"

typedef struct {
    int unk0;
    int unk4;
} Unk_021c61e8_b;

int func_ov020_021c412c(Ov020Node *a, void *record) {
    Unk_021c61e8_b *b = record;
    if (a->kind < 6u && a->pair == 0x18d9) {
        if ((a->value & 0xff) == b->unk0) {
            b->unk4 = (a->value >> 8) & 0xff;
        }
    }
    return 0;
}
