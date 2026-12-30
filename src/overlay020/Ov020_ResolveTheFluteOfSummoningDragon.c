#include "game/ov020_chain_state.h"
#include "game/ov020_duel.h"
#include "game/ov020_player_fields.h"
#include "game/ov020_player_types.h"
#include "game/ov020_turn_view.h"

extern void Ov020_BeginEventGroup(void);
extern int Ov020_CanActivateTheFluteOfSummoningDragon(Ov020Effect *effect, Ov020Effect *context);
extern int func_ov020_022036a8(int player, int slot, int index);
extern void Ov020_FormatText(char *destination, int format, const char *replacement);
extern void Ov020_ShowPrompt(int player, int text);
extern int Ov020_AskYesNo(int text);
extern void func_ov020_0222c5a4(int (*filter)(int player, int slot, int index));
extern void Ov020_StartSpecialSummonAskPosition(int player, Ov020CardWord *card, int arg2, u32 arg3);
extern void Ov020_EndEventGroup(void);

int Ov020_ResolveTheFluteOfSummoningDragon(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    char text[0x100];
    u32 i;

    if (effect->effectNegated) {
        return 0;
    }
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        gOv020_Chain.resolveValue = 0;
        gOv020_Chain.resolveResult--;
        Ov020_BeginEventGroup();
        /* fall through */
    case 0x7f:
        if (Ov020_CanActivateTheFluteOfSummoningDragon(effect, 0)) {
            if (gOv020_PlayerTypes[effect->player] == 1) {
                i = 0;
                if (i < gOv020_HandCounts[effect->player & 1].value) {
                    do {
                        if (func_ov020_022036a8(effect->player, 0xb, i)) {
                            gOv020_Chain.resolveValue2 = i;
                            data_ov020_0228204c.dialogResult = 1;
                            return 0x7c;
                        }
                        i++;
                    } while (i < gOv020_Duel.players[effect->player & 1].handCount);
                }
                data_ov020_0228204c.dialogResult = 0;
            } else if (gOv020_Chain.resolveValue == 0) {
                /* a message number is accepted in place of the replacement text */
                Ov020_FormatText(text, 0x24, (const char *)0x1f5);
                Ov020_ShowPrompt(effect->player, (int)text);
                data_ov020_0228204c.dialogResult = 1;
            } else {
                Ov020_AskYesNo(0x23);
            }
            return 0x7e;
        }
        return 0x64;
    case 0x7e:
        if (data_ov020_0228204c.dialogResult == 0) {
            return 0x64;
        }
        func_ov020_0222c5a4(func_ov020_022036a8);
        return 0x7d;
    case 0x7d:
        if (Ov020_IsTargetPicked() == 0) {
            return 0x7f;
        }
        gOv020_Chain.resolveValue2 = data_ov020_0228204c.selectedIndex;
        return 0x7c;
    case 0x7c:
        Ov020_StartSpecialSummonAskPosition(effect->player,
                &gOv020_Duel.players[effect->player & 1].hand[gOv020_Chain.resolveValue2], 1, 0);
        gOv020_Chain.resolveValue++;
        return gOv020_Chain.resolveValue >= 2 ? 0x64 : 0x7f;
    case 0x64:
        Ov020_EndEventGroup();
        return 0;
    }
    return 0;
}
