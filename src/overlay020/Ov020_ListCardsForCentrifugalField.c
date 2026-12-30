#include "game/ov020_shared.h"

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} UnkCard;

typedef struct {
    u8 pad0[0x14];
    u32 unk14;
    u8 pad18[0x3fc];
    UnkCard unk414[1];
    u8 pad418[0x3b4];
} UnkPlayer;

extern Ov020PlayerCount data_ov020_02281060[];
extern UnkPlayer data_ov020_0228104c[];

extern int func_ov020_02218e78(int fusionId, int card);
extern int func_ov020_021c5168(int player, int fromPlayer, int idx);
extern void func_ov020_022222b8(int player, int loc, int idx);

void Ov020_ListCardsForCentrifugalField(int player, int unusedCard, int fusionId) {
    u32 i = 0;

    if (data_ov020_02281060[player & 1].count > i) {
        do {
            if (func_ov020_02218e78(fusionId, data_ov020_0228104c[player & 1].unk414[i].id) != 0 &&
                func_ov020_021c5168(player, player, i) != 0) {
                func_ov020_022222b8(player, 14, i);
            }
            i++;
        } while (i < data_ov020_0228104c[player & 1].unk14);
    }
}
