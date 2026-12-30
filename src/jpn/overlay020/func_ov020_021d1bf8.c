#include "../game/ov020_player.h"
#include "../game/ov020_turn_view.h"

extern void Ov020_QueueSetSlotFlag(int player, int slot, int bit, int enabled);
extern void Ov020_QueueRemoveSlotEffect(int player, int slot, int effectId, int value);
extern void Ov020_QueueUpdateEffectNodeToClear(int player, int slot, int effectId, int value);
extern void Ov020_QueueSetSlotCounter(int player, int slot, int value);
extern void Ov020_QueueRemoveFieldLinksFromSlot(int lo, int hi);
extern void func_ov020_021d3f54(int player, int slot, int kind);
extern int Ov020_GetSlotSpellCounterCount(int player, int slot);
extern void Ov020_QueueChangeCappedCounters(int player, int slot, int change);
extern void func_ov020_021d3c64(int player, int index, int checkFlip, int card, int extra);
extern void Ov020_RefreshProhibitionExceptions(int player, int slot);

void func_ov020_021d1bf8(int player, int slot, int disabled) {
    int cardId;

    if (disabled == ((Ov020_GetSlot(player, slot)->flags >> 5) & 1)) {
        return;
    }
    cardId = Ov020_GetSlot(player, slot)->card.id;
    Ov020_QueueSetSlotFlag(player, slot, 5, disabled);
    if (Ov020_GetSlot(player, slot)->faceUp == 0) {
        return;
    }
    if (slot <= 4) {
        if (disabled == 0) {
            return;
        }
        switch (cardId) {
        case 0x10ac:
        case 0x10c6:
        case 0x1153:
        case 0x1184:
        case 0x120e:
        case 0x12ac:
        case 0x1337:
        case 0x1397:
        case 0x147a:
        case 0x1482:
        case 0x1527:
        case 0x154c:
        case 0x154d:
        case 0x1645:
        case 0x17ed:
            Ov020_QueueRemoveSlotEffect(player, slot, cardId, 1);
            break;
        case 0x13b2:
            Ov020_QueueUpdateEffectNodeToClear(player, slot, cardId, 1);
            break;
        case 0x1009:
            Ov020_QueueSetSlotFlag(player, slot, 4, 0);
            Ov020_QueueRemoveSlotEffect(player, slot, cardId, 1);
            break;
        case 0x12bb:
        case 0x1654:
        case 0x1688:
            Ov020_QueueSetSlotCounter(player, slot, 0);
            break;
        case 0x1388:
            Ov020_QueueRemoveSlotEffect(player, slot, cardId, 1);
            Ov020_QueueSetSlotCounter(player, slot, 0);
            break;
        case 0x14fc:
            Ov020_QueueRemoveFieldLinksFromSlot(player, slot);
            break;
        case 0x13ad:
            Ov020_QueueSetSlotFlag(player, slot, 4, 0);
            break;
        case 0x1281:
        case 0x1284:
            func_ov020_021d3f54(player, slot, 0xd);
            break;
        case 0x12a6:
            func_ov020_021d3f54(player, slot, 0xc);
            break;
        }
        if (Ov020_GetSlotSpellCounterCount(player, slot) != 0) {
            Ov020_QueueChangeCappedCounters(player, slot, -Ov020_GetSlotSpellCounterCount(player, slot));
        }
    } else {
        switch (cardId) {
        case 0x1360:
        case 0x1495:
            if (++data_ov020_0227f9cc.unka00 >= 20u) {
                data_ov020_0227f9cc.unka00 = 0;
                func_ov020_021d3c64(player, slot, 0, 0, 0);
            }
            return;
        case 0x1368:
            if (disabled == 0) {
                Ov020_RefreshProhibitionExceptions(player, slot);
            }
            return;
        case 0x17ff:
        case 0x184a:
            if (disabled != 0) {
                Ov020_QueueRemoveFieldLinksFromSlot(player, slot);
            }
            return;
        }
    }
}
