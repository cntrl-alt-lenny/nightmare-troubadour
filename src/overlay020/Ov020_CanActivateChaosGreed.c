#include "game/ov020_effect.h"

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} Unk_Player;

extern Unk_Player gOv020_RemovedCounts[];
extern Unk_Player gOv020_Duel_GraveCount[];
extern Unk_Player gOv020_Duel_DeckCount[];

int Ov020_CanActivateChaosGreed(Ov020Effect *effect) {
    int result = 0;
    int ready = 0;
    int player = effect->player & 1;

    if (gOv020_RemovedCounts[player].unk0 >= 4 && gOv020_Duel_GraveCount[player].unk0 == 0) {
        ready = 1;
    }
    if (ready && gOv020_Duel_DeckCount[player].unk0 >= 2) {
        result = 1;
    }
    return result;
}
