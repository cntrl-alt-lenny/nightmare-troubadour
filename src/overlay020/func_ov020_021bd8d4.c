#include "game/ov020_shared.h"

typedef struct Ov020Node {
    u16 unk0;
    u16 unk2_0 : 4;
    u16 unk2_4 : 4;
    u16 unk2_8 : 8;
    u16 unk4;
    u16 unk6;
} Ov020Node;

typedef struct {
    u8 pad0[0xa0];
    Ov020_021bc960 unkA0[2];
} Ov020Battle;

typedef struct {
    u8 pad0[0x11a8];
    Ov020Node unk11A8[0x100];
} Unk_0228104c;

extern Ov020Node data_ov020_022821f4[];
extern Ov020_022821fa data_ov020_022821fa[];
extern Ov020Battle gOv020_Battle;
extern Unk_0228104c data_ov020_0228104c;

extern void func_ov020_021bbe28(void *dst, int size);
extern Ov020_021bc960 *func_ov020_021ca8b8(int player, int slot);

void func_ov020_021bd8d4(int index) {
    int player;
    int slot;
    int i;
    u32 next = data_ov020_022821fa[index].unk0;

    func_ov020_021bbe28(&data_ov020_022821f4[index], sizeof(Ov020Node));
    for (player = 0; player < 2; player++) {
        for (slot = 0; slot <= 11; slot++) {
            if (index == func_ov020_021ca8b8(player, slot)->chain) {
                func_ov020_021ca8b8(player, slot)->chain = (u16)next;
            }
        }
        if (index == gOv020_Battle.unkA0[player].chain) {
            gOv020_Battle.unkA0[player].chain = (u16)next;
        }
    }
    for (i = 1; i < 0x100; i++) {
        if (index == data_ov020_0228104c.unk11A8[i].unk6) {
            data_ov020_0228104c.unk11A8[i].unk6 = (u16)next;
        }
    }
}
