#include <runtime/string.h>
#include "../game/ov011_shared.h"
#include "../game/named_deck.h"

extern char data_ov011_02290998[];

void func_ov011_0227c4f0(NamedDeck *dst) {
    strcpy(dst->name, data_ov011_02290998);
    dst->language = data_ov011_022908b8.unk100;
}
