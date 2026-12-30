#include "game/ov020_shared.h"

typedef struct {
    int (*unk0)(int player, int card);
    int pad4[3];
} Unk_0227c568;

extern const Ov020_0227c560 data_ov020_0227c560[];
extern Unk_0227c568 data_ov020_0227c568[];

int func_ov020_0222bda4(int player, int card) {
    unsigned int i;

    for (i = 0; i < 11; i++) {
        if (card == data_ov020_0227c560[i].unk0) {
            return data_ov020_0227c568[i].unk0(player, card);
        }
    }
    return 0;
}
