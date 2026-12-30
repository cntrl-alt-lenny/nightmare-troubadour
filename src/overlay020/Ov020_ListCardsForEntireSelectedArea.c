#include "game/ov020_shared.h"

extern Ov020PlayerCount data_ov020_0228105c[];
extern Ov020PlayerCount data_ov020_02281060[];
extern Ov020PlayerCount data_ov020_02281064[];
extern Ov020PlayerCount data_ov020_02281068[];

extern void func_ov020_022222b8(int player, int loc, int idx);

/* The second parameter is not used. */
void Ov020_ListCardsForEntireSelectedArea(int player, int unused, int loc) {
    int i;
    int count;

    switch (loc) {
    case 14:
        count = data_ov020_02281060[player & 1].count;
        break;
    case 12:
        count = data_ov020_02281064[player & 1].count;
        break;
    case 15:
        count = data_ov020_02281068[player & 1].count;
        break;
    case 13:
        count = data_ov020_0228105c[player & 1].count;
        break;
    }

    for (i = 0; i < count; i++) {
        func_ov020_022222b8(player, loc, i);
    }
}
