#include "../game/ov020_core.h"
#include "../game/ov020_player.h"

extern u32 Card_GetLevel(int id);

void func_ov020_022460b0(int player, int slot, Ov020CardStats *stats) {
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
        stats->values[3] = Card_GetLevel(id);
        if (stats->values[3] <= 4) {
            stats->values[4] = 1200;
            stats->values[5] = 1000;
        } else {
            stats->values[4] = 2100;
            stats->values[5] = 1800;
        }
        stats->values[2] = 0;
        stats->values[1] = 0;
        stats->values[0] = 0;
    } else {
        Ov020_ComputeCardStats(player, slot, stats);
    }
}
