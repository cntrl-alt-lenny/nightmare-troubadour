#include "game/ov020_player.h"
#include "game/ov020_turn_view.h"

extern int Ov020_IsCardActiveAt(int a, int b, u32 c);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int Ov020_FindFreeMonsterZone(int player);
extern int Ov020_CanSpecialSummon(int player);
extern void func_ov020_021ddc08(int player, u16 a, int b);
extern void func_ov020_02241118(int player, Ov020CardWord *card, int unk2, int unk3, u32 unk4);
extern void Ov020_QueueRemoveSlotEffect(int player, int slot, int effectId, int value);

int func_ov020_02234db0(int turnPlayer) {
    while (data_ov020_0228204c.scanIndex < 10) {
        int player = turnPlayer ^ (data_ov020_0228204c.scanIndex / 5);
        int slot = data_ov020_0228204c.scanIndex % 5;
        int id = Ov020_GetSlot(player, slot)->card.id;

        /* the original looks the slot up a second time and ignores the result */
        Ov020_GetSlot(player, slot);
        if (Ov020_IsCardActiveAt(player, slot, 0x12a0) && Ov020_SlotHasEffect(player, slot, 0x12a0)
                && Ov020_FindFreeMonsterZone(player) >= 0 && Ov020_CanSpecialSummon(player)) {
            Ov020CardWord card = {0};

            card.id = 0x13fb;
            card.player = player;
            func_ov020_021ddc08(player, id, slot);
            func_ov020_02241118(player, &card, 1, 0, 1);
            Ov020_QueueRemoveSlotEffect(player, slot, 0x12a0, 1);
            return 0;
        }
        data_ov020_0228204c.scanIndex++;
    }
    return 1;
}
