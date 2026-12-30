#include "../game/ov020_slot_stats.h"
#include "../game/ov020_player.h"
#include "../game/ov020_turn_view.h"

extern int func_ov020_021c7d80(int player);
extern int Ov020_CountFreeMonsterZones(int player);
extern void func_ov020_021dbb4c(int player, u16 a, int b);
extern void func_ov020_0223efb8(int player, Ov020CardWord *card, int unk2, int unk3, u32 unk4);

int func_ov020_02235294(int player) {
    while (data_ov020_0227fc6c.scanIndex < 5) {
        int slot = data_ov020_0227fc6c.scanIndex + 5;
        int id = Ov020_GetSlot(player, slot)->card.id;

        if (Ov020_IsCardActiveAt(player, slot, 0x13ff) != 0 &&
            func_ov020_021c7d80(player) != 0 &&
            Ov020_CountFreeMonsterZones(player) != 0) {
            Ov020CardWord card = {0};

            card.id = 0x14fa;
            card.player = player;
            func_ov020_021dbb4c(player, id, slot);
            func_ov020_0223efb8(player, &card, 1, 0, 1);
            data_ov020_0227fc6c.scanIndex++;
            return 0;
        }
        data_ov020_0227fc6c.scanIndex++;
    }
    return 1;
}
