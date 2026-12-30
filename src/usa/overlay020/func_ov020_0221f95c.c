#include "../game/ov020_chain_state.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_player_fields.h"
#include "../game/ov020_shared.h"

extern int func_ov020_021c3fbc(int player, int copy);
extern int Ov020_FindFreeMonsterZone(int player);
extern int Card_IsMonster(int id);
extern int Ov020_CountInHand(int player, int cardId);
extern int func_ov020_021c4ba4(int player, int slot);
extern int Ov020_CanTribute(int tributingPlayer, int player, int slot);
extern int Ov020_IsZoneUsable(int player, int slot);
extern int func_ov020_0221f8d8(int *values, int index, int target, int limit);

int func_ov020_0221f95c(Ov020Effect *effect, int player, int area, int index) {
    int levels[42];
    int count;
    int ritual = data_ov020_0227bcc4[effect->targets[0]].unk0_0;
    int limit;
    int remaining;
    int level;
    int slot, selectedSlot, side;
    u32 i;

    remaining = gOv020_Chain.resolveValue;
    limit = gOv020_Chain.resolveValue2;

    if (area == 11) {
        Ov020CardWord *card = &gOv020_Duel.players[player & 1].hand[index];
        int id = card->id;

        level = func_ov020_021c3fbc(player, card->player + card->index * 2);
        if (player != effect->player) {
            return 0;
        }
        if (Ov020_FindFreeMonsterZone(effect->player) < 0) {
            return 0;
        }
        if (!Card_IsMonster(id)) {
            return 0;
        }
        if (id == ritual && Ov020_CountInHand(player, (u16)id) < 2) {
            return 0;
        }
    } else if (area + index <= 4) {
        /* The slot lookup still runs here even though the result is ignored. */
        Ov020_GetSlot(player, area + index);
        level = func_ov020_021c4ba4(player, area + index);
        if (!Ov020_CanTribute(effect->player, player, area + index)) {
            return 0;
        }
        if (Ov020_IsUnaffectedBySpell(player, area + index, 0)) {
            return 0;
        }
        if (player != effect->player && !Ov020_GetSlot(player, area + index)->faceUp) {
            return 0;
        }
        if (Ov020_FindFreeMonsterZone(effect->player) < 0 &&
            (player != effect->player || !Ov020_IsZoneUsable(player, area + index))) {
            return 0;
        }
    } else {
        return 0;
    }

    if (level == 0) {
        return 0;
    }
    if (level >= remaining && level < remaining + limit) {
        return 1;
    }
    if (limit >= level) {
        limit = level;
    }
    remaining -= level;
    count = 0;
    i = 0;
    if (i < gOv020_HandCounts[effect->player & 1].value) {
        do {
            int id = gOv020_Duel.players[effect->player & 1].hand[i].id;

            if (area == 11 && index == i) {
                continue;
            }
            if (!Card_IsMonster(id)) {
                continue;
            }
            if (id == ritual) {
                ritual = -1;
            } else if (count < 42) {
                Ov020CardWord *card = &gOv020_Duel.players[effect->player & 1].hand[i];
                levels[count++] = func_ov020_021c3fbc(effect->player, card->player + card->index * 2);
            }
        } while (++i < gOv020_Duel.players[effect->player & 1].handCount);
    }
    selectedSlot = area + index;
    for (side = 0; side < 2; side++) {
        for (slot = 0; slot < 5; slot++) {
            if (!Ov020_CanTribute(effect->player, side, slot) || Ov020_IsUnaffectedBySpell(side, slot, 0)) {
                continue;
            }
            if (player == side && slot == selectedSlot) {
                continue;
            }
            if (player != side && !Ov020_GetSlot(side, slot)->faceUp) {
                continue;
            }
            if (count < 42) {
                levels[count++] = func_ov020_021c4ba4(side, slot);
            }
        }
    }
    return func_ov020_0221f8d8(levels, count - 1, remaining, limit);
}
