#include "game/ov011_shared.h"

extern char data_ov011_02279b58[];
extern Ov011_02279a78 data_ov011_02279a78;

void func_ov011_02265500(u8 *param) {
    strcpy(data_ov011_02279b58, (const char *)(param + 1));
    data_ov011_02279a78.unk100 = param[0];
}
