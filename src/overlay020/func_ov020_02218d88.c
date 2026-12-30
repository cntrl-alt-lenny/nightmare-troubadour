#include "game/ov020_shared.h"

extern Ov020_02280274 data_ov020_02280274;
extern int Card_HasSameName(int first, int second);

int func_ov020_02218d88(int card) {
    int i;

    for (i = 0; i < data_ov020_02280274.unk598; i++) {
        if (Card_HasSameName(card, data_ov020_02280274.unk5a4[i])) {
            return 1;
        }
    }
    return 0;
}
