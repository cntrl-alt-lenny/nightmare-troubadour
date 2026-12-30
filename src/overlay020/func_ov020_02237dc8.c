#include "game/ov020_player.h"
#include "game/ov020_turn_view.h"

extern int Ov020_IsCardActiveAt(int a, int b, u32 c);
extern int Ov020_GetEquippedSlot(int player, int slot);
extern int Ov020_GetSlotLinkKind(int player, int slot, int sourcePlayer, int sourceSlot);
extern void func_ov020_021ddc08(int player, u16 a, int b);
extern int Ov020_GetSlotAttack(int player, int slot);
extern int Ov020_DestroySlotBySourceId(int player, int slot, int opposing, int sourceCardId);
extern int func_ov020_021c006c(int player, int slot, int cardId, int sourceSlot, int check);
extern int Ov020_IsUnaffectedBySpell(int a, int b, int c);
extern void Ov020_QueueLoseLifePointsByEffect(int player, int amount, int byOpponent, u16 cardId);

int func_ov020_02237dc8(int player) {
    while (data_ov020_0228204c.scanIndex < 5) {
        int opponent = 1 - player;
        int slot = data_ov020_0228204c.scanIndex + 5;
        int id = Ov020_GetSlot(opponent, slot)->card.id;
        if (Ov020_IsCardActiveAt(opponent, slot, 0x1286) != 0) {
            int equipped = Ov020_GetEquippedSlot(opponent, slot);
            u8 targetPlayer = equipped;
            u8 targetSlot = (u16)equipped >> 8;
            if (equipped != 0xffff
                    && Ov020_GetSlot(opponent, slot)->counter == 0
                    && Ov020_GetSlotLinkKind(targetPlayer, targetSlot, opponent, slot) == 10) {
                func_ov020_021ddc08(opponent, id, slot);
                Ov020_DestroySlotBySourceId(opponent, slot, 0, 0);
                if (func_ov020_021c006c(targetPlayer, targetSlot, id, slot, 1) != 0
                        && Ov020_IsUnaffectedBySpell(targetPlayer, targetSlot, targetPlayer != opponent) == 0) {
                    Ov020_DestroySlotBySourceId(targetPlayer, targetSlot, targetPlayer != opponent, id);
                }
                Ov020_QueueLoseLifePointsByEffect(1 - opponent, Ov020_GetSlotAttack(targetPlayer, targetSlot), 1, 0x1286);
                data_ov020_0228204c.scanIndex++;
                return 0;
            }
        }
        data_ov020_0228204c.scanIndex++;
    }
    return 1;
}
