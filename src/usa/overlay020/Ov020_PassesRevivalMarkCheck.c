#include "../game/ov020_duel.h"
#include "../game/ov020_summon_rules.h"

extern int Card_IsSpecialSummonOnly(int card);

/* A card that can only be Special Summoned needs its mark, any other card passes. */
int Ov020_PassesRevivalMarkCheck(Ov020CardWord *card) {
    if (Card_IsSpecialSummonOnly(card->id) != 0) {
        return card->marked;
    }
    return 1;
}
