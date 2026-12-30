#include "game/ov020_shared.h"

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} UnkCard;

typedef struct {
    u8 pad0[0x18];
    u32 unk18;
    u8 pad1c[0x3bc];
    UnkCard unk3d8[0xfd];
} UnkPlayer;

extern UnkPlayer data_ov020_0228104c[];
extern Ov020PlayerCount data_ov020_02281064[];

extern int func_0202ab44(int card);
extern void func_ov020_022222b8(int player, int loc, int idx);

void Ov020_ListCardsForDirectFusionSummons(int player) {
    u32 i = 0;

    if (data_ov020_02281064[player & 1].count > i) {
        do {
            if (func_0202ab44(data_ov020_0228104c[player & 1].unk3d8[i].id)) {
                func_ov020_022222b8(player, 12, i);
            }
            i++;
        } while (i < data_ov020_0228104c[player & 1].unk18);
    }
}
