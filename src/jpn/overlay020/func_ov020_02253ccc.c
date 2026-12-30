#include "../game/ov020_effect.h"
#include "../game/ov020_player_fields.h"

extern int func_ov020_021c04cc(int player, int slot);
extern int Ov020_AiCompareBoards(int player);
extern int Ov020_CountSpellsAndTrapsWithFilters(int player, int countFaceUp, int countFaceDown, int includeFieldZone);
extern int Card_GetFlipKind(int id);

int func_ov020_02253ccc(int player, int slot) {
    int id;

    if (func_ov020_021c04cc(player, slot) != 0) {
        id = Ov020_GetSlot(player, slot)->card.id;
        switch (id) {
        case 0x16fa:
            return 1;
        case 0x11f5:
            return gOv020_HandCounts[player & 1].value <= 5;
        case 0xffa:
        case 0x1086:
        case 0x119b:
        case 0x11c3:
        case 0x1200:
        case 0x1227:
        case 0x152a:
        case 0x152b: {
            Ov020Effect effect = { 0 };

            effect.player = player;
            effect.slot = slot;
            effect.id = id;
            effect.copy = Ov020_GetSlot(player, slot)->card.player + Ov020_GetSlot(player, slot)->card.index * 2;
            effect.category = 1;
            if (Ov020_CountFittingSlotsOf(&effect, 1 - player) == 0) {
                return 0;
            }
            break;
        }
        case 0x1331:
        case 0x1369:
            if (Ov020_AiCompareBoards(player) >= 0) {
                return 0;
            }
            break;
        case 0x11f0:
            if (Ov020_CountSpellsAndTrapsWithFilters(1 - player, 0, 1, 1) < 2) {
                return 0;
            }
            break;
        }
        return Card_GetFlipKind(id);
    }
    return 0;
}
