#include "game/ov020_duel.h"
#include "game/ov020_shared.h"

typedef struct {
    u32 card;
    int (*function)(Ov020Effect *effect, Ov020Effect *previous);
} CardFunctionEntry;

extern const CardFunctionEntry gOv020_AiMainPhaseOneCards[0x8b];
extern u32 Card_GetType(int id);
extern int Ov020_CountInGraveByExactId(int side, u32 id);
extern int Ov020_CanPlayHandOrSetCard(Ov020Effect *effect, Ov020Effect *other);

int Ov020_AiUsesGraverobber(Ov020Effect *effect) {
    Ov020Effect copy = *effect;
    int i = 0;

    if (gOv020_Duel.players[effect->player & 1].lifePoints <= 2000) {
        return 0;
    }
    for (; gOv020_AiMainPhaseOneCards[i].card != 0x1379; i++) {
        copy.id = gOv020_AiMainPhaseOneCards[i].card;
        if (Card_GetType(copy.id) == 0x16 &&
            Ov020_CountInGraveByExactId(1 - effect->player, copy.id) != 0 &&
            gOv020_AiMainPhaseOneCards[i].function(&copy, 0) != 0 &&
            Ov020_CanPlayHandOrSetCard(&copy, 0) != 0) {
            data_ov020_0227f858.unk10 = copy.id;
            return 1;
        }
    }
    return 0;
}
