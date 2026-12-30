#include "game/ov020_shared.h"

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 2;
    u32 unk0_15 : 2;
    u32 unk0_17 : 15;
} UnkCard;

typedef struct {
    u8 pad0[0x14];
    u32 unk14;
    u8 pad18[0x3fc];
    UnkCard unk414[0xee];
} UnkPlayer;

extern UnkPlayer data_ov020_0228104c[];
extern Ov020PlayerCount data_ov020_02281060[];

extern void func_ov020_022222b8(int player, int loc, int idx);

void Ov020_ListGraveFusionMaterials(int player) {
    u32 i = 0;

    if (data_ov020_02281060[player & 1].count > i) {
        do {
            if (data_ov020_0228104c[player & 1].unk414[i].unk0_15 == 2) {
                func_ov020_022222b8(player, 14, i);
            }
            i++;
        } while (i < data_ov020_0228104c[player & 1].unk14);
    }
}
