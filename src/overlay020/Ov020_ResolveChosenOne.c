#include "game/ov020_chain_state.h"
#include "game/ov020_duel.h"
#include "game/ov020_turn_view.h"

typedef struct {
    u8 pad0[0x6c];
    u16 unk6c;
} Unk_02282a4c;

extern Unk_02282a4c data_ov020_02282a4c;

extern int Ov020_CanActivateSummonOneWithTwoNonMonsters(Ov020Effect *effect, void *context);
extern void Ov020_ShowPrompt(int player, int text);
extern int func_ov020_0220e444(int player, int slot, int index);
extern void func_ov020_0222c5a4(int (*filter)(int player, int slot, int index));
extern void Ov020_QueueShowTargetCopy(int player, int area, int value);
extern void Ov020_FormatDialogNumber(char *destination, const char *format, int value);
extern void func_ov020_0222c570(int (*filter)(int player, int slot, int index));
extern void func_ov020_02238c94(int player, int id, u16 *choices, int count);
extern int Ov020_GetRawCardIdAt(int player, int slot, int index);
extern char *Card_GetName(int id);
extern void Ov020_FormatText(char *destination, int format, const char *replacement);
extern void func_ov020_021d4d9c(int player, Ov020CardWord *card, int a);
extern int Card_IsMonster(int id);
extern void Ov020_StartSpecialSummonAskPosition(int player, Ov020CardWord *card, int arg2, u32 arg3);

int Ov020_ResolveChosenOne(Ov020Effect *effect, void *context) {
    int i;
    int index;
    u16 swap;
    Ov020CardWord *card;

    if (effect->effectNegated) {
        return 0;
    }
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (Ov020_CanActivateSummonOneWithTwoNonMonsters(effect, context) == 0) {
            return 0;
        }
        effect->choiceCount = 0;
        Ov020_ShowPrompt(effect->player, 0x49);
        func_ov020_0222c5a4(func_ov020_0220e444);
        return 0x7f;
    case 0x7f:
        if (Ov020_IsTargetPicked() == 0) {
            return 0x80;
        }
        index = data_ov020_0228204c.selectedIndex;
        card = gOv020_Duel.players[effect->player & 1].hand;
        Ov020_QueueShowTargetCopy(effect->player, 0xb, card[index].index * 2 + card[index].player);
        effect->targets[effect->choiceCount] = index;
        effect->choiceCount++;
        return 0x7e;
    case 0x7e: {
        char text[0x100];

        /* the format is a text number here, not an address */
        Ov020_FormatDialogNumber(text, (const char *)0x4b, 2);
        Ov020_ShowPrompt(effect->player, (int)text);
        func_ov020_0222c5a4(func_ov020_0220e444);
        return 0x7d;
    }
    case 0x7d:
        if (Ov020_IsTargetPicked() == 0) {
            return 0x7e;
        }
        index = data_ov020_0228204c.selectedIndex;
        card = gOv020_Duel.players[effect->player & 1].hand;
        Ov020_QueueShowTargetCopy(effect->player, 0xb, card[index].index * 2 + card[index].player);
        effect->targets[effect->choiceCount] = index;
        effect->choiceCount++;
        return 0x7c;
    case 0x7c:
        func_ov020_0222c570(func_ov020_0220e444);
        return 0x7b;
    case 0x7b:
        if (Ov020_IsTargetPicked() == 0) {
            return 0x7c;
        }
        index = data_ov020_0228204c.selectedIndex;
        card = gOv020_Duel.players[effect->player & 1].hand;
        Ov020_QueueShowTargetCopy(effect->player, 0xb, card[index].index * 2 + card[index].player);
        effect->targets[effect->choiceCount] = index;
        effect->choiceCount++;
        return 0x7a;
    case 0x7a:
        for (i = 2; i > 0; i--) {
            index = Ov020_Random(i + 1);
            swap = effect->targets[index];
            effect->targets[index] = effect->targets[i];
            effect->targets[i] = swap;
        }
        func_ov020_02238c94(1 - effect->player, effect->id, effect->targets, 3);
        return 0x79;
    case 0x79:
        for (i = 0; i < 3; i++) {
            if (data_ov020_02282a4c.unk6c == Ov020_GetRawCardIdAt(effect->player, 0xb, effect->targets[i])) {
                gOv020_Chain.resolveValue = i;
                break;
            }
        }
        card = gOv020_Duel.players[effect->player & 1].hand;
        index = effect->targets[gOv020_Chain.resolveValue];
        Ov020_QueueShowTargetCopy(effect->player, 0xb, card[index].index * 2 + card[index].player);
        return 0x78;
    case 0x78: {
        char text[0x100];

        Ov020_FormatText(text, 0x108,
                Card_GetName(Ov020_GetRawCardIdAt(effect->player, 0xb,
                        effect->targets[gOv020_Chain.resolveValue])));
        Ov020_ShowPrompt(effect->player, (int)text);
        return 0x77;
    }
    case 0x77:
        for (i = 0; i < 3; i++) {
            if (i != gOv020_Chain.resolveValue) {
                func_ov020_021d4d9c(effect->player, Ov020_GetCardWord(effect->player, 0xb, effect->targets[i]), 0);
                effect->targets[gOv020_Chain.resolveValue] -=
                        effect->targets[gOv020_Chain.resolveValue] > effect->targets[i] ? 1 : 0;
            }
        }
        return 0x76;
    case 0x76:
        card = Ov020_GetCardWord(effect->player, 0xb, effect->targets[gOv020_Chain.resolveValue]);
        if (Card_IsMonster(card->id)) {
            Ov020_StartSpecialSummonAskPosition(effect->player, card, 1, 0);
        } else {
            func_ov020_021d4d9c(effect->player, card, 0);
        }
        return 0;
    }
    return 0;
}
