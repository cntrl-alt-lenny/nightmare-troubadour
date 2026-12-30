#include "game/ov020_chain_state.h"
#include "game/ov020_duel.h"
#include "game/ov020_player_fields.h"
#include "game/ov020_player_types.h"
#include "game/ov020_turn_view.h"

typedef struct {
    u8 pad0[0x6c];
    u16 unk6c;
} Unk_02282a4c;

extern Unk_02282a4c data_ov020_02282a4c;
extern int Ov020_TryDestroyFirstTarget(Ov020Effect *effect);
extern int Ov020_FindFreeSpellZone(int player);
extern int Card_IsMonster(int id);
extern int func_ov020_021ca0fc(int player);
extern int Ov020_IsSpellTrapSetBlocked(int cardId);
extern int Ov020_AskYesNo(int text);
extern void Ov020_RequestChooseHandCard(int player, int effectId);
extern int func_ov020_021daf00(int player, int idx, int flag);

int Ov020_ResolveDustTornado(Ov020Effect *effect) {
    u32 i;
    int found;

    if (effect->effectNegated) {
        return 0;
    }
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        Ov020_TryDestroyFirstTarget(effect);
        return 0x7f;
    case 0x7f:
        if (gOv020_HandCounts[effect->player & 1].value == 0) {
            return 0;
        }
        if (Ov020_FindFreeSpellZone(effect->player) == -1) {
            return 0;
        }
        found = 0;
        i = 0;
        if (i < gOv020_HandCounts[effect->player & 1].value) {
            do {
                int id = gOv020_Duel.players[effect->player & 1].hand[i].id;

                if (Card_IsMonster(id) == 0 && func_ov020_021ca0fc(effect->player) != 0
                        && Ov020_IsSpellTrapSetBlocked(id) == 0) {
                    found = 1;
                    break;
                }
                i++;
            } while (i < gOv020_Duel.players[effect->player & 1].handCount);
        }
        if (!found) {
            return 0;
        }
        if (gOv020_PlayerTypes[effect->player] == 1) {
            data_ov020_0228204c.dialogResult = 0;
        } else {
            Ov020_AskYesNo(0x2d);
        }
        return 0x7e;
    case 0x7e:
        if (data_ov020_0228204c.dialogResult == 0) {
            return 0;
        }
        Ov020_RequestChooseHandCard(effect->player, effect->id);
        return 0x7d;
    case 0x7d:
        func_ov020_021daf00(effect->player, data_ov020_02282a4c.unk6c, 0);
        return 0;
    }
    return 0;
}
