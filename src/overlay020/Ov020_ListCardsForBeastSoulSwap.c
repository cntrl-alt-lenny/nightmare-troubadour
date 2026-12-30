#include "game/ov020_effect.h"
#include "game/ov020_shared.h"

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} UnkCard;

typedef struct {
    u8 pad0[0x158];
    UnkCard hand[0x19d];
} UnkPlayer;

extern UnkPlayer data_ov020_0228104c[];
extern Ov020_02280274 data_ov020_02280274;

extern int Card_IsMonster(int id);
extern u32 Card_GetType(int id);
extern int func_ov020_021c6078(int player, int card);
extern int func_0202af8c(int card);
extern int func_0202ab44(int card);
extern void func_ov020_022222b8(int player, int loc, int idx);

/* The second parameter is not used. */
void Ov020_ListCardsForBeastSoulSwap(int player, int unused, int handIndex) {
    int id = data_ov020_0228104c[player & 1].hand[handIndex].id;

    if (Card_IsMonster(id) == 0) {
        return;
    }
    if (Card_GetType(id) != 11) {
        return;
    }
    if (data_ov020_02280274.unk484->targets[2] !=
            func_ov020_021c6078(player, data_ov020_0228104c[player & 1].hand[handIndex].player +
                    data_ov020_0228104c[player & 1].hand[handIndex].index * 2)) {
        return;
    }
    if (func_0202af8c(id) != 0) {
        return;
    }
    if (func_0202ab44(id) == 0) {
        return;
    }
    func_ov020_022222b8(player, 11, handIndex);
}
