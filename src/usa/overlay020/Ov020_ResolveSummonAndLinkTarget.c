#include "../game/ov020_chain_state.h"
#include "../game/ov020_effect_steps.h"
#include "../game/ov020_player.h"
#include "../game/ov020_shared.h"

extern int Ov020_FindInGrave(int player, int idx);
extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_CanSpecialSummon(int player);
extern u32 Card_GetIcon(int id);
extern void Ov020_BeginEventGroup(void);
extern void func_ov020_0223efb8(int player, Ov020CardWord *card, int faceUp, int position, u32 sourceAndFlags);
extern void Ov020_QueueEquipLink(int player, u16 equip, u16 target);
extern void Ov020_EndEventGroup(void);

int Ov020_ResolveSummonAndLinkTarget(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int position;
    int copy;
    int index;

    if (effect->copy != Ov020_GetSlot(effect->player, effect->slot)->card.player +
            Ov020_GetSlot(effect->player, effect->slot)->card.index * 2) {
        return 0;
    }
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        copy = effect->targets[0];
        index = Ov020_FindInGrave(effect->player, copy);
        if (index < 0) {
            index = Ov020_FindInGrave(1 - effect->player, copy);
        }
        if (effect->effectNegated || effect->choiceCount != 1 || index < 0 ||
                Ov020_CountFreeMonsterZones(effect->player) == 0 ||
                Ov020_CanSpecialSummon(effect->player) == 0) {
            if (Card_GetIcon(effect->id) == 3) {
                effect->sendToGrave = 1;
            }
            return 0;
        }
        Ov020_BeginEventGroup();
        switch (effect->id) {
        case 0x17b7:
            position = 1;
            break;
        default:
            position = 0;
            break;
        case 0x1880:
        case 0x1881:
            position = 2;
            break;
        }
        func_ov020_0223efb8(effect->player, Ov020_GetCardWordByCopy(copy), 1, position, 0x20);
        return 0x7f;
    case 0x7f:
        switch (effect->id) {
        case 0x137d:
        case 0x17b7:
            Ov020_QueueAddSlotEffect(effect->player, data_ov020_0227d460.slot,
                    (u16)((u8)effect->player | ((u8)effect->slot << 8)), 0x17, 0);
            break;
        case 0x1366:
        case 0x15e6:
        case 0x1880:
        case 0x1881:
            Ov020_QueueEquipLink(effect->player,
                    (u16)((u8)effect->player | ((u8)effect->slot << 8)),
                    (u16)((u8)effect->player | ((u8)data_ov020_0227d460.slot << 8)));
            break;
        }
        return 0x64;
    case 0x64:
        Ov020_EndEventGroup();
        return 0;
    }
    return 0;
}
