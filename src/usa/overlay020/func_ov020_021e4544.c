#include "../game/ov020_slot_stats.h"
#include "../game/ov020_core.h"
#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int Ov020_CanTribute(int tributingPlayer, int player, int slot);
extern int Card_IsToken(int id);

int func_ov020_021e4544(Ov020Effect *effect, int player, int slot) {
    Ov020CardStats stats;

    if (Ov020_CanTribute(effect->player, player, slot) != 0) {
        if (effect->player == player || Ov020_GetSlot(player, slot)->faceUp != 0) {
            Ov020_ComputeCardStats(player, slot, &stats);
            switch (effect->id) {
            case 0x123b:
                if (stats.attack <= 1000 && stats.values[2] == 2) {
                    return 1;
                }
                return 0;
            case 0x14e4:
                return stats.values[1] == 1;
            case 0x14ee:
                return Card_IsToken(stats.id) == 0;
            case 0x188c:
                if (stats.attack >= 2000 && stats.values[2] == 2) {
                    return 1;
                }
                return 0;
            case 0x188d:
                if (Ov020_IsCardActiveAt(player, slot, 0x18c7) != 0) {
                    return 1;
                }
                switch (stats.values[2]) {
                case 3:
                case 4:
                case 5:
                case 6:
                    if (effect->targets[0] & (1 << stats.values[2])) {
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
