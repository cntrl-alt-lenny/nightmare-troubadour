#include "game/ov020_chain_state.h"
#include "game/ov020_duel.h"
#include "game/ov020_player_fields.h"
#include "game/ov020_player_types.h"
#include "game/ov020_turn_view.h"

extern int Ov020_CountMonsters(int player);
extern int Ov020_CanSpecialSummon(int player);
extern int Ov020_CountFreeMonsterZones(int player);
extern int func_ov020_02207728(int player, int slot, int index);
extern void func_ov020_0224dcf4(int player, int id, int (*filter)(int player, int slot, int index));
extern char *Card_GetTypeName(int type);
extern void Ov020_FormatText(char *destination, int format, const char *replacement);
extern void Ov020_ShowPrompt(int player, int text);
extern void func_ov020_0222c5a4(int (*filter)(int player, int slot, int index));
extern void Ov020_StartSpecialSummonAskPosition(int player, Ov020CardWord *card, int arg2, u32 arg3);

int Ov020_ResolveCallOfTheMummy(Ov020Effect *effect, struct Ov020Effect *previous) {
    char text[0x100];
    u32 i;

    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (Ov020_CountMonsters(effect->player) != 0) {
            return 0;
        }
        if (Ov020_CanSpecialSummon(effect->player) == 0) {
            return 0;
        }
        if (Ov020_CountFreeMonsterZones(effect->player) == 0) {
            return 0;
        }
        i = 0;
        if (gOv020_HandCounts[effect->player & 1].value > i) {
            do {
                if (func_ov020_02207728(effect->player, 11, i) != 0) {
                    if (gOv020_PlayerTypes[effect->player] == 1) {
                        func_ov020_0224dcf4(effect->player, effect->id, func_ov020_02207728);
                    } else {
                        Ov020_FormatText(text, 0x24, Card_GetTypeName(2));
                        Ov020_ShowPrompt(effect->player, (int)text);
                        func_ov020_0222c5a4(func_ov020_02207728);
                    }
                    return 0x7f;
                }
                i++;
            } while (i < gOv020_Duel.players[effect->player & 1].handCount);
        }
        return 0;
    case 0x7f:
        if (Ov020_IsTargetPicked() == 0) {
            return 0x80;
        }
        gOv020_Chain.resolveValue = data_ov020_0228204c.selectedIndex;
        return 0x7e;
    case 0x7e:
        Ov020_StartSpecialSummonAskPosition(effect->player,
                &gOv020_Duel.players[effect->player & 1].hand[gOv020_Chain.resolveValue], 1, 0);
        return 0;
    }
    return 0;
}
