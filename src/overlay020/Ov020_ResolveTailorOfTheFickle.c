typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 swapPlayer : 1;
    u16 startOK : 1;
    u16 unk4_0 : 2;
    u16 effectNegated : 1;
    u16 unk4_3 : 13;
    u16 unk6;
    u16 targets[5];
} Ov020Effect;

extern int Ov020_IsTargetStillThere(Ov020Effect *effect, int index, int *location);
extern int Ov020_EffectStillFitsSlot(Ov020Effect *effect, int player, int slot);
extern int func_ov020_021bc568(int player, int slot, int targetPlayer, int targetSlot);
extern int Ov020_GetEquippedSlot(int player, int slot);
extern void Ov020_ChangeEquipTarget(u16 equip, u16 target);

int Ov020_ResolveTailorOfTheFickle(Ov020Effect *effect) {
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
        if (!func_ov020_021bc568(equipPlayer, equipSlot, monsterPlayer, monsterSlot)) {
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
