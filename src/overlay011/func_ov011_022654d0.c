#include <runtime/string.h>
#include "game/ov011_shared.h"
#include "game/named_deck.h"

extern char data_ov011_02279b58[];

void func_ov011_022654d0(NamedDeck *dst) {
    strcpy(dst->name, data_ov011_02279b58);
    dst->language = data_ov011_02279a78.unk100;
}
