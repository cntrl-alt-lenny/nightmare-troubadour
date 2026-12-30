#include "game/ov020_player.h"
#include "game/ov020_turn_view.h"

extern int Ov020_IsCardActiveAt(int a, int b, u32 c);
extern int func_ov020_021c9e3c(int player);
extern int Ov020_CountFreeMonsterZones(int player);
extern void func_ov020_021ddc08(int player, u16 a, int b);
extern void func_ov020_02241118(int player, Ov020CardWord *card, int unk2, int unk3, u32 unk4);

int func_ov020_022373f4(int player) {
    while (data_ov020_0228204c.scanIndex < 5) {
        int slot = data_ov020_0228204c.scanIndex + 5;
        int id = Ov020_GetSlot(player, slot)->card.id;

        if (Ov020_IsCardActiveAt(player, slot, 0x13ff) != 0 &&
            func_ov020_021c9e3c(player) != 0 &&
            Ov020_CountFreeMonsterZones(player) != 0) {
            Ov020CardWord card = {0};

            card.id = 0x14fa;
            card.player = player;
            func_ov020_021ddc08(player, id, slot);
            func_ov020_02241118(player, &card, 1, 0, 1);
            data_ov020_0228204c.scanIndex++;
            return 0;
        }
        data_ov020_0228204c.scanIndex++;
    }
    return 1;
}
