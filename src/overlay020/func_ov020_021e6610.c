#include "game/ov020_effect.h"
#include "game/ov020_player.h"

extern int Ov020_CanTribute(int tributingPlayer, int player, int slot);
extern void Ov020_ComputeCardStats(int player, int slot, int *stats);
extern int Card_IsToken(int id);
extern int Ov020_IsCardActiveAt(int a, int b, u32 c);

int func_ov020_021e6610(Ov020Effect *effect, int player, int slot) {
    int stats[6];

    if (Ov020_CanTribute(effect->player, player, slot) != 0) {
        if (effect->player == player || Ov020_GetSlot(player, slot)->faceUp != 0) {
            Ov020_ComputeCardStats(player, slot, stats);
            switch (effect->id) {
            case 0x123b:
                if (stats[4] <= 1000 && stats[2] == 2) {
                    return 1;
                }
                return 0;
            case 0x14e4:
                return stats[1] == 1;
            case 0x14ee:
                return Card_IsToken(stats[0]) == 0;
            case 0x188c:
                if (stats[4] >= 2000 && stats[2] == 2) {
                    return 1;
                }
                return 0;
            case 0x188d:
                if (Ov020_IsCardActiveAt(player, slot, 0x18c7) != 0) {
                    return 1;
                }
                switch (stats[2]) {
                case 3:
                case 4:
                case 5:
                case 6:
                    if (effect->targets[0] & (1 << stats[2])) {
                        return 0;
                    }
                    return 1;
                }
                break;
            }
        }
    }
    return 0;
}
