#include "game/ov020_chain_state.h"
#include "game/ov020_player_fields.h"
#include "game/ov020_player_types.h"
#include "game/ov020_turn_view.h"

typedef struct {
    u8 pad0[0x6c];
    u16 replyValues[2];
} Unk_02282a4c;

extern Unk_02282a4c data_ov020_02282a4c;

extern int Ov020_ResolveReviveSelf(Ov020Effect *effect, Ov020Effect *previous);
extern void func_ov020_021b88fc(int text, int first, int second, int third, int fourth, u32 flags);
extern void Ov020_RequestCardPromptWithValue(int player, int effectId, int value);
extern void Ov020_RequestCardListChoice(int player, int effectId, int value);
extern void func_ov020_021dbd6c(int player, u16 card, int arg2, int arg3);
extern void Ov020_ShowPrompt(int player, int text);
extern void Ov020_RequestShowOtherDeck(int player);
extern void Ov020_QueueDeckShuffle(int player);

int Ov020_ResolveReviveOrSendChosenDeckKind(Ov020Effect *effect, Ov020Effect *previous) {
    if (effect->event == 2) {
        return Ov020_ResolveReviveSelf(effect, previous);
    }
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (gOv020_Duel_DeckCount[(1 - effect->player) & 1].value == 0) {
            return 0;
        }
        if (gOv020_PlayerTypes[effect->player] == 1) {
            data_ov020_0228204c.dialogResult = 0;
        } else {
            func_ov020_021b88fc(0x104, 0x1b8, 0x1b9, 0x1ba, 0, 0xf);
        }
        return 0x7f;
    case 0x7f:
        gOv020_Chain.targetIndex = data_ov020_0228204c.dialogResult;
        Ov020_RequestCardPromptWithValue(1 - effect->player, effect->id, data_ov020_0228204c.dialogResult);
        return 0x7e;
    case 0x7e:
        Ov020_RequestCardListChoice(1 - effect->player, effect->id, gOv020_Chain.targetIndex);
        return 0x7d;
    case 0x7d:
        if (data_ov020_02282a4c.replyValues[0] != 0) {
            func_ov020_021dbd6c(1 - effect->player, data_ov020_02282a4c.replyValues[0], 0, 1);
            return 0x7b;
        }
        Ov020_ShowPrompt(effect->player, 0xd);
        return 0x7c;
    case 0x7c:
        Ov020_RequestShowOtherDeck(effect->player);
        return 0x7b;
    case 0x7b:
        Ov020_QueueDeckShuffle(1 - effect->player);
        return 0;
    }
    return 0;
}
