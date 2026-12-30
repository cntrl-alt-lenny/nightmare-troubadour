#include "../game/ov020_duel.h"
#include "../game/ov020_request_values.h"
#include "../game/ov020_turn_view.h"

extern int Card_IsMonster(int id);
extern u32 Card_GetType(int id);
extern int Ov020_SlotHasEffectValue(int player, int slot, int effectId, int value);

int func_ov020_02238d68(int player, int area, int index) {
    if (player == data_ov020_0227fc6c.requestPlayer && area == 0xb) {
        u16 flags = data_ov020_0228066c.requestValues[1];
        int monstersOnly = flags & 1;
        int trapsOnly = flags & 4;
        int spellsOnly = flags & 8;
        int id = gOv020_Duel.players[player & 1].hand[index].id;

        if (monstersOnly && Card_IsMonster(id) == 0) {
            return 0;
        }
        if (spellsOnly && Card_GetType(id) != 0x16) {
            return 0;
        }
        if (trapsOnly && Card_GetType(id) == 0x16) {
            return 0;
        }
        return Ov020_SlotHasEffectValue(player, 0xb, 0x12a1,
                       gOv020_Duel.players[player & 1].hand[index].player +
                               gOv020_Duel.players[player & 1].hand[index].index * 2) ? 0 : 0x800;
    }
    return 0;
}
