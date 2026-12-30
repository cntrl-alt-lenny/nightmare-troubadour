#include "game/ov020_shared.h"

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} UnkCard;

typedef struct {
    u8 pad0[0xc];
    u32 unkc;
    u32 unk10;
    u8 pad14[0x144];
    UnkCard unk158[0x50];
    UnkCard unk298[0x14d];
} UnkPlayer;

extern UnkPlayer data_ov020_0228104c[];
extern Ov020PlayerCount data_ov020_02281058[];
extern Ov020PlayerCount data_ov020_0228105c[];

extern void func_ov020_022222b8(int player, int loc, int idx);

/* The second parameter is not used. */
void Ov020_ListCardsForExactIdInHandOrDeck(int player, int unused, int card) {
    u32 i = 0;

    if (data_ov020_02281058[player & 1].count > i) {
        do {
            if (card == data_ov020_0228104c[player & 1].unk158[i].id) {
                func_ov020_022222b8(player, 11, i);
            }
            i++;
        } while (i < data_ov020_0228104c[player & 1].unkc);
    }
    i = 0;
    if (data_ov020_0228105c[player & 1].count > i) {
        do {
            if (card == data_ov020_0228104c[player & 1].unk298[i].id) {
                func_ov020_022222b8(player, 13, i);
            }
            i++;
        } while (i < data_ov020_0228104c[player & 1].unk10);
    }
}
