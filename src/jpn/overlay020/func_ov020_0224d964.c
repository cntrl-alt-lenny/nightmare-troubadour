#include "../game/ov020_duel.h"
#include "../game/ov020_player_fields.h"
#include "../game/ov020_turn_view.h"

typedef int (*Filter)(int player, int slot, int index);

extern u32 Card_GetLevel(int id);
extern int func_ov020_02244934(int player, int level, int cardId);
extern int func_ov020_021c3d0c(int player, u32 cardId);
extern int func_ov020_0224b640(int player, int targetId);
extern int Ov020_CountInGraveByExactId(int side, u32 id);

int func_ov020_0224d964(int player, Filter filter) {
    u32 index;
    int highestLevelIndex = -1;
    int nightAssailant = -1;
    int serpent = -1;
    int unlimited = -1;
    int fallback = -1;
    int id;

    index = 0;
    if (index < gOv020_HandCounts[player & 1].value) {
        do {
            if (!filter(player, 11, index)) {
                continue;
            }
            id = gOv020_Duel.players[player & 1].hand[index].id;
            if ((int)Card_GetLevel(id) > 4) {
                if (highestLevelIndex < 0 ||
                        (int)Card_GetLevel(id) > (int)Card_GetLevel(
                                gOv020_Duel.players[player & 1].hand[highestLevelIndex].id)) {
                    highestLevelIndex = index;
                }
            }
            switch (id) {
            case 0x1181:
                serpent = index;
                break;
            case 0x179a:
                nightAssailant = index;
                break;
            }
            if (func_ov020_02244934(player, 1, (u16)id) == 0) {
                if (unlimited < 0 || Ov020_Random(2)) {
                    unlimited = index;
                }
            } else {
                if (fallback < 0 || Ov020_Random(2)) {
                    fallback = index;
                }
            }
        } while (++index < gOv020_Duel.players[player & 1].handCount);
    }
    if (func_ov020_021c3d0c(player, 0x12ea) > -1 || func_ov020_021c3d0c(player, 0x1366) > -1 ||
            func_ov020_0224b640(player, 0x137d)) {
        if (highestLevelIndex >= 0) {
            return highestLevelIndex;
        }
    }
    if (Ov020_CountInGraveByExactId(player, 0x179a) && data_ov020_0227f9cc.phase != 5) {
        if (nightAssailant >= 0) {
            return nightAssailant;
        }
    }
    if (serpent >= 0) {
        return serpent;
    }
    if (unlimited >= 0) {
        return unlimited;
    }
    return fallback;
}
