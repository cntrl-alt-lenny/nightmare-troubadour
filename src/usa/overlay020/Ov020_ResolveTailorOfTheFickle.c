#include "../game/ov020_effect.h"

extern int func_ov020_021ba4b4(int player, int slot, int targetPlayer, int targetSlot);
extern int Ov020_GetEquippedSlot(int player, int slot);

int Ov020_ResolveTailorOfTheFickle(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int equip, monster;
    int monsterPlayer, monsterSlot, equipPlayer, equipSlot;

    if (effect->effectNegated) {
        return 0;
    }
    if (Ov020_IsTargetStillThere(effect, 0, &equip) &&
            Ov020_IsTargetStillThere(effect, 1, &monster)) {
        equipPlayer = (u8)equip;
        equipSlot = (u8)((u16)equip >> 8);
        monsterPlayer = (u8)monster;
        monsterSlot = (u8)((u16)monster >> 8);
        if (!Ov020_EffectStillFitsSlot(effect, equipPlayer, equipSlot)) {
            return 0;
        }
        if (!func_ov020_021ba4b4(equipPlayer, equipSlot, monsterPlayer, monsterSlot)) {
            return 0;
        }
        if (monster == Ov020_GetEquippedSlot(equipPlayer, equipSlot)) {
            return 0;
        }
        if (Ov020_GetEquippedSlot(equipPlayer, equipSlot) != 0xffff) {
            Ov020_ChangeEquipTarget((u16)equip, (u16)monster);
        }
    }
    return 0;
}
