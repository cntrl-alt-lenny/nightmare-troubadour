#include "../game/ov020_slot_effects.h"
#include "../game/ov020_duel_info.h"
#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"
#include "../game/ov020_turn_view.h"

extern int Card_IsMonster(int id);
extern int Card_IsUsableByEitherPlayer(int id);
extern int Ov020_CanUseFaceUpEffect(Ov020Effect *effect, Ov020Effect *other);
extern int Ov020_IsSlotProhibited(int player, int slot);
extern int func_ov020_021c06ec(int player, int slot);
extern int func_ov020_021c0610(int player, int slot);
extern int func_ov020_021c0310(int player, int slot);
extern int func_ov020_021c018c(int player, int slot, int mode);

int Ov020_GetMonsterActionMask(int card, int player, int slot) {
    Ov020Slot *entry = Ov020_GetSlot(player, slot);
    int actions = 0;

    if (slot > 4) {
        return actions;
    }
    if (player == (gOv020_DuelInfo.localPlayer ^ 1)) {
        if (Card_IsMonster(card) && entry->faceUp && Card_IsUsableByEitherPlayer(card)) {
            Ov020Effect effect = {0};

            effect.id = card;
            effect.player = (u16)player;
            effect.swapPlayer = 1;
            effect.slot = (u16)slot;
            effect.event = 0;
            effect.category = 3;
            effect.copy = (u16)(Ov020_GetSlot(player, slot)->card.player +
                Ov020_GetSlot(player, slot)->card.index * 2);
            data_ov020_0227fc6c.actionBlockReason = 4;
            if (Ov020_CanUseFaceUpEffect(&effect, 0)) {
                actions |= 8;
            }
        }
        return actions;
    }
    switch (data_ov020_0227fc6c.phase) {
    case 2:
    case 4:
        if (Ov020_IsSlotProhibited(player, slot)) {
            if (player == gOv020_DuelInfo.localPlayer) {
                data_ov020_0227fc6c.actionBlockReason = 0x10;
            }
        } else if (func_ov020_021c06ec(player, slot)) {
            if (entry->faceUp) {
                if (entry->battlePosition) {
                    actions |= 0x100;
                } else {
                    actions |= 0x200;
                }
            } else {
                if (!entry->battlePosition) {
                    actions |= 0x200;
                }
                if (func_ov020_021c0610(player, slot)) {
                    actions |= 0x20;
                }
            }
        }
        break;
    case 3:
        if (!func_ov020_021c0310(player, slot)) {
            data_ov020_0227fc6c.actionBlockReason = 7;
            if (func_ov020_021c018c(player, slot, 1)) {
                actions |= 1;
            }
        } else {
            data_ov020_0227fc6c.actionBlockReason = 8;
        }
        break;
    }
    if (Ov020_GetSlot(player, slot)->faceUp && Card_IsMonster(card) &&
        Ov020_HasPlayerStartedEffect(card)) {
        Ov020Effect effect = {0};

        effect.id = card;
        effect.player = (u16)player;
        effect.slot = (u16)slot;
        effect.event = 0;
        effect.category = 3;
        effect.copy = (u16)(Ov020_GetSlot(player, slot)->card.player +
            Ov020_GetSlot(player, slot)->card.index * 2);
        data_ov020_0227fc6c.actionBlockReason = 4;
        if (Ov020_CanUseFaceUpEffect(&effect, 0)) {
            actions |= 8;
        }
    }
    return actions;
}
