#include "game/ov011_shared.h"

extern char data_ov011_02279b58[];
extern Ov011_02279a78 data_ov011_02279a78;

void func_ov011_022654d0(char *dst) {
    strcpy(dst + 1, data_ov011_02279b58);
    dst[0] = data_ov011_02279a78.unk100;
}
