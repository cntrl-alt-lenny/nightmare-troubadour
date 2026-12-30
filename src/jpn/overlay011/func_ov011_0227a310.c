#include <runtime/string.h>
#include "../game/ov011_shared.h"
#include "../game/named_deck.h"

extern char data_ov011_0228e7b8[];

void func_ov011_0227a310(NamedDeck *dst) {
    strcpy(dst->name, data_ov011_0228e7b8);
    dst->language = data_ov011_0228e6d8.unk100;
}
