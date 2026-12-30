/* func_ov020_021bdc34, Ov002_FindInExtraDeck. Index the array in place: 1.2 makes the walking pointers itself and
 * they get the registers of the original. With OTHER, the pointers of the sister project, they do not. */
typedef unsigned int u32;
typedef struct { u32 id : 13, low : 1, rest : 8, high : 7, top : 3; } Card;
typedef struct { u32 f0, f4, f8, extraCount, f10[(0x158 - 0x10) / 4]; Card extra[(0x7cc - 0x158) / 4]; } Player;
extern Player data_ov020_0228104c[2];
#define PLAYER data_ov020_0228104c[player & 1]

int func_ov020_021bdc34(int player, int copy) {
#ifndef OTHER
    u32 i;

    for (i = 0; i < PLAYER.extraCount; i++) {
        if (copy == PLAYER.extra[i].high * 2 + PLAYER.extra[i].low) {
            return i;
        }
    }
#else
    u32 i = 0;

    if (i < PLAYER.extraCount) {
        Player *side = &PLAYER;
        Card *card = side->extra;
        do {
            if (copy == card->high * 2 + card->low) {
                return i;
            }
            i++;
            card++;
        } while (i < side->extraCount);
    }
#endif
    return -1;
}
