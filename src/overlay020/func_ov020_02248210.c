#include "game/ov020_player.h"

extern void Ov020_ComputeCardStats(int player, int slot, int *stats);
extern u32 Card_GetLevel(int id);

void func_ov020_02248210(int player, int slot, int *stats) {
    int id;

    if (Ov020_GetSlot(player, slot)->faceUp == 0) {
        id = Ov020_GetSlot(player, slot)->card.id;
        switch (id) {
        case 0x1527:
        case 0x1528:
        case 0x152a:
        case 0x152b:
        case 0x152c:
        case 0x152d:
        case 0x152e:
        case 0x1533:
        case 0x1534:
        case 0x1535:
        case 0x16fa:
        case 0x186e:
        case 0x18b3:
        case 0x18ba:
        case 0x18bb:
        case 0x18bd:
            Ov020_ComputeCardStats(player, slot, stats);
            return;
        }
        stats[3] = Card_GetLevel(id);
        if (stats[3] <= 4) {
            stats[4] = 1200;
            stats[5] = 1000;
        } else {
            stats[4] = 2100;
            stats[5] = 1800;
        }
        stats[2] = 0;
        stats[1] = 0;
        stats[0] = 0;
    } else {
        Ov020_ComputeCardStats(player, slot, stats);
    }
}
