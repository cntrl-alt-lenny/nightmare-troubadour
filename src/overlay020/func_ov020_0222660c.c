#include "game/ov020_shared.h"

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} UnkCard;

typedef struct {
    u8 pad0[0x14];
    u32 unk14;
    u8 pad18[0x3fc];
    UnkCard unk414[0xee];
} UnkPlayer;

extern UnkPlayer data_ov020_0228104c[];
extern Ov020PlayerCount data_ov020_02281060[];

extern int Card_IsMonster(int id);
extern void func_ov020_022222b8(int player, int loc, int idx);

void func_ov020_0222660c(int player) {
    u32 i = 0;

    if (data_ov020_02281060[(1 - player) & 1].count > i) {
        do {
            if (Card_IsMonster(data_ov020_0228104c[(1 - player) & 1].unk414[i].id)) {
                func_ov020_022222b8(1 - player, 14, i);
            }
            i++;
        } while (i < data_ov020_0228104c[(1 - player) & 1].unk14);
    }
}
