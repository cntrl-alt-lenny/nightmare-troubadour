#include "game/ov020_duel.h"
#include "game/ov020_turn_view.h"

typedef struct {
    u8 pad0[0x5e];
    u16 unk5e;
} Unk_02282a4c;

extern Unk_02282a4c data_ov020_02282a4c;
extern int Card_IsMonster(int id);
extern u32 Card_GetType(int id);
extern int Ov020_SlotHasEffectValue(int player, int slot, int effectId, int value);

int func_ov020_0223aec8(int player, int area, int index) {
    if (player == data_ov020_0228204c.requestPlayer && area == 0xb) {
        u16 flags = data_ov020_02282a4c.unk5e;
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
