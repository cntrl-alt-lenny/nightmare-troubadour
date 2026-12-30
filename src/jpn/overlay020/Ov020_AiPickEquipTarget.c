#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int Ov020_FitsSlotEquipTarget(Ov020Effect *effect, int player, int slot);
extern int Ov020_GetSlotAttack(int player, int slot);
extern int func_ov020_021be4c4(int player, int slot, int a);
extern int func_ov020_021bf788(int player, int slot, int mode);
extern u32 Card_GetType(int id);
extern int func_ov020_021bac78(int player, int slot, int sourceId);

int Ov020_AiPickEquipTarget(Ov020Effect *effect, int player, int exclude, int allowFallback) {
    int i;
    int bestSlot = -1;
    int bestScore = -1;
    int score;

    for (i = 0; i < 5; i++) {
        if (i == exclude) {
            continue;
        }
        if (Ov020_GetSlot(player, i)->card.id == 0) {
            continue;
        }
        if (Ov020_GetSlot(player, i)->faceUp == 0) {
            continue;
        }
        if (Ov020_FitsSlotEquipTarget(effect, player, i) == 0) {
            continue;
        }
        score = Ov020_GetSlotAttack(player, i);
        if (player != func_ov020_021be4c4(player, i, 1)) {
            continue;
        }
        if (func_ov020_021bf788(player, i, 1) == 0) {
            continue;
        }
        switch (effect->id) {
        case 0x165d:
            score -= 1000;
            if (score < 1000) {
                score = -1;
            }
            break;
        case 0x1318:
        case 0x1661:
            score -= 500;
            if (score < 1500) {
                score = -1;
            }
            break;
        }
        switch (Ov020_GetSlot(player, i)->card.id) {
        case 0xff8:
        case 0x112d:
            if (effect->id == 0x1238) {
                return i;
            }
            break;
        case 0x1193:
            score += 500;
            break;
        case 0x13c3:
            if (effect->id != 0x150c) {
                score = -1;
            }
            break;
        case 0x1596:
            score = -1;
            break;
        }
        if (Card_GetType(effect->id) != 0x17) {
            if (func_ov020_021bac78(player, i, 0x1660) != 0) {
                score = -1;
            }
        }
        if (bestScore < score) {
            bestScore = score;
            bestSlot = i;
        }
    }
    if (allowFallback != 0 && bestSlot == -1) {
        for (i = 0; i < 5; i++) {
            if (i == exclude) {
                continue;
            }
            if (Ov020_GetSlot(player, i)->card.id == 0) {
                continue;
            }
            if (Ov020_GetSlot(player, i)->faceUp == 0) {
                continue;
            }
            if (Ov020_FitsSlotEquipTarget(effect, player, i) != 0) {
                return i;
            }
        }
    }
    return bestSlot;
}
