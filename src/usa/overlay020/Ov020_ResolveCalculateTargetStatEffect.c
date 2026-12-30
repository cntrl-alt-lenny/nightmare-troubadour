#include "../game/ov020_effect.h"
#include "../game/ov020_player_fields.h"

extern int Ov020_CountMonstersInGrave(int player);
extern int Ov020_GetSlotDefense(int player, int slot);
extern int Ov020_GetSlotAttack(int player, int slot);
extern int Ov020_TryAddSlotEffect(Ov020Effect *effect, int player, int slot, u16 keyOrSource,
        u16 kindAndParameter, u16 value);
extern int Card_IsToken(int id);
extern int Card_GetAttack(int id);

int Ov020_ResolveCalculateTargetStatEffect(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int value;
    int player;
    int slot;
    int i;
    int target;

    if (Ov020_IsTargetStillThere(effect, 0, 0) != 0) {
        target = Ov020_GetTargetSlot(effect, 0);
        player = (u8)target;
        slot = (u8)((u16)target >> 8);
        if (Ov020_EffectStillFitsSlot(effect, player, slot) != 0) {
            value = 0;
            switch (effect->id) {
            case 0x1492:
                value = Ov020_CountMonstersInGrave(effect->player);
                break;
            case 0x14be:
                value = effect->targets[2];
                break;
            case 0x1511:
                value = 1 - effect->player;
                break;
            case 0x16ce:
                value = Ov020_GetSlotDefense(player, slot);
                if (value >= 0xffff) {
                    value = 0xffff;
                }
                break;
            case 0x16e3:
                value = gOv020_HandCounts[(1 - effect->player) & 1].value;
                break;
            case 0x1890:
                for (i = 0; i <= 4; i++) {
                    if (i != slot && Ov020_GetSlot(effect->player, i)->card.id != 0 &&
                            Ov020_GetSlot(effect->player, i)->faceUp != 0 &&
                            Ov020_GetSlot(effect->player, i)->battlePosition == 0) {
                        value += Ov020_GetSlotAttack(effect->player, i);
                        Ov020_TryAddSlotEffect(effect, effect->player, i, effect->id, 2, 1);
                    }
                }
                if (value >= 0xffff) {
                    value = 0xffff;
                }
                break;
            case 0x18ca:
                if (Card_IsToken(effect->targets[1]) == 0) {
                    value = Card_GetAttack(effect->targets[1]);
                }
                break;
            }
            Ov020_TryAddSlotEffect(effect, player, slot, effect->id, 2, (u16)value);
        }
    }
    return 0;
}
