#include "../game/ov020_player_fields.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_battle.h"
#include "../game/ov020_field_counts.h"

/* Needs cards 0x15ca, 0x15cb and 0x15cc face up. Returns 2 if the opponent holds cards, else 1. */
int Ov020_CanActivateWithThreeSpecificCards(Ov020Effect *effect, Ov020Effect *unusedContext) {
    if (Ov020_CountFaceUpCardsOf(effect->player, 0x15ca) == 0) {
        return 0;
    }
    if (Ov020_CountFaceUpCardsOf(effect->player, 0x15cb) == 0) {
        return 0;
    }
    if (Ov020_CountFaceUpCardsOf(effect->player, 0x15cc) == 0) {
        return 0;
    }
    if (gOv020_HandCounts[(1 - effect->player) & 1].value != 0) {
        return 2;
    }
    return 1;
}
