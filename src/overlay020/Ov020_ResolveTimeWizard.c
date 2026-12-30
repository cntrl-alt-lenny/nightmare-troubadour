#include "game/ov020_chain_state.h"
#include "game/ov020_list_actions.h"
#include "game/ov020_player.h"
#include "game/ov020_player_types.h"
#include "game/ov020_turn_view.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u16 unk4_0 : 2;
    u16 effectNegated : 1;
    u16 unk4_3 : 13;
} Ov020EffectView;

typedef struct {
    u32 id : 13;
    u32 copyLow : 1;
    u32 unk0_14 : 8;
    u32 copyHigh : 7;
    u32 unk0_29 : 3;
} Ov020CardWordView;

typedef struct {
    u8 pad0[0x6c];
    u16 unk6c;
    u16 unk6e;
} Unk_02282a4c;

typedef int (*Ov020SlotTest)(Ov020EffectView *effect, int player, int slot);
extern Unk_02282a4c data_ov020_02282a4c;

extern unsigned int Ov020_Random(unsigned int upperBound);
extern int Ov020_AskForCoinChoice(int text);
extern void Ov020_RequestCoinToss(int player, int slot, int count, int prediction);
extern int Ov020_DestroySlots(Ov020Effect *effect, int mask);
extern int Ov020_CanSpecialSummon(int player);
extern int Ov020_CountSlotsWhere(Ov020EffectView *effect, Ov020SlotTest test);
extern int Ov020_GetSlotAttack(int player, int slot);
extern void Ov020_DealEffectDamage(Ov020EffectView *effect, int side, int amount);
extern char *Card_GetName(int id);
extern void Ov020_FormatText(char *destination, int format, const char *replacement);
extern int Ov020_AskYesNo(int text);
extern void Ov020_ShowPrompt(int player, int text);
extern void func_ov020_0222c53c(Ov020SlotTest filter);
extern int Ov020_TributeOwnSlot(int player, int slot);
extern void Ov020_StartSpecialSummonAskPosition(int player, Ov020CardWordView *card, int faceUp, u32 sourceAndFlags);
extern int func_ov020_021d46c0(int player, Ov020CardWordView *card);
extern void Ov020_QueueDeckShuffle(int player);
extern int Ov020_FitsDarkMagicianTribute(Ov020EffectView *effect, int player, int slot);

int Ov020_ResolveTimeWizard(Ov020EffectView *effect) {
    char question[256], halfQuestion[256], prompt[256];
    int i, attack;

    if (effect->effectNegated) {
        return 0;
    }
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (gOv020_PlayerTypes[effect->player] == 1) {
            data_ov020_0228204c.dialogResult = Ov020_Random(2);
        } else {
            Ov020_AskForCoinChoice(0x38);
        }
        return 0x7f;
    case 0x7f:
        Ov020_RequestCoinToss(effect->player, effect->slot, 1, data_ov020_0228204c.dialogResult == 0);
        return 0x7e;
    case 0x7e:
        if (data_ov020_02282a4c.unk6e) {
            Ov020_DestroySlots((Ov020Effect *)effect, 0x1f << ((1 - effect->player) * 16));
            if (Ov020_CountListableCards(effect->player, effect->id, 0) > 0 &&
                    Ov020_CanSpecialSummon(effect->player) &&
                    Ov020_CountSlotsWhere(effect, Ov020_FitsDarkMagicianTribute)) {
                return 0x78;
            }
        } else {
            attack = 0;
            for (i = 0; i < 5; i++) {
                if (Ov020_GetSlot(effect->player, i)->card.id) {
                    attack += Ov020_GetSlotAttack(effect->player, i);
                }
            }
            Ov020_DestroySlots((Ov020Effect *)effect, 0x1f << (effect->player * 16));
            Ov020_DealEffectDamage(effect, effect->player, attack >> 1);
        }
        return 0xa;
    case 0x78:
        if (gOv020_PlayerTypes[effect->player] == 1) {
            data_ov020_0228204c.dialogResult = 0;
        } else {
            Ov020_FormatText(halfQuestion, 0x39, Card_GetName(0xfc9));
            /* A text argument is a message number or the address of a string. */
            Ov020_FormatText(question, (int)halfQuestion, Card_GetName(0x146e));
            Ov020_AskYesNo((int)question);
        }
        return 0x77;
    case 0x77:
        if (data_ov020_0228204c.dialogResult == 0) {
            return 0xa;
        }
        Ov020_FormatText(prompt, 0x13, Card_GetName(0xfc9));
        Ov020_ShowPrompt(effect->player, (int)prompt);
        func_ov020_0222c53c(Ov020_FitsDarkMagicianTribute);
        return 0x6d;
    case 0x6d:
        if (Ov020_IsTargetPicked() == 0) {
            return 0x77;
        }
        Ov020_TributeOwnSlot(data_ov020_0228204c.selectedPlayer,
                data_ov020_0228204c.selectedArea + data_ov020_0228204c.selectedIndex);
        return 0x64;
    case 0x64:
        Ov020_OpenCardList(effect->player, 6, effect->id, 0);
        return 0x63;
    case 0x63:
        Ov020_StartSpecialSummonAskPosition(effect->player, (Ov020CardWordView *)Ov020_GetChosenListCard(), 1, 1);
        return 0x61;
    case 0x61:
        if (Ov020_CountListableCards(effect->player, 0x146e, 0) <= 0) {
            return 0xa;
        }
        Ov020_ShowPrompt(effect->player, 0x3c);
        return 0x60;
    case 0x60:
        Ov020_OpenCardList(effect->player, 6, 0x146e, 0);
        return 0x5f;
    case 0x5f:
        if (func_ov020_021d46c0(effect->player, (Ov020CardWordView *)Ov020_GetChosenListCard())) {
            Ov020_QueueDeckShuffle(effect->player);
        }
        return 0xa;
    }
    return 0;
}
