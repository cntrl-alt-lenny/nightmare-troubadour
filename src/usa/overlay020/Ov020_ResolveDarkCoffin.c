#include "../game/ov020_prompt.h"
#include "../game/ov020_chain_state.h"
#include "../game/ov020_player_fields.h"
#include "../game/ov020_request_values.h"

extern int Ov020_CountMonsters(int player);
extern void Ov020_RequestCardPrompt(int player, int effectId);
extern int func_ov020_021eaff4(int id, int index);
extern void Ov020_FormatText(char *destination, int format, const char *replacement);
extern void Ov020_RequestRandomDiscard(int player, int opposingEffect, int count);
extern void Ov020_RequestChooseEffectTarget(int player, int effectId, int value);
extern int Ov020_DestroySlot(Ov020Effect *effect, int player, int slot);

int Ov020_ResolveDarkCoffin(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    char text[0x100];

    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (gOv020_HandCounts[(1 - effect->player) & 1].value != 0 ||
                Ov020_CountMonsters(1 - effect->player) != 0) {
            Ov020_RequestCardPrompt(1 - effect->player, effect->id);
            return 0x7f;
        }
        return 0;
    case 0x7f:
        Ov020_FormatText(text, 0x108, (const char *)func_ov020_021eaff4(effect->id, data_ov020_0228066c.replyValues[0]));
        Ov020_ShowPrompt(effect->player, Ov020_TextMessage(text));
        return 0x7e;
    case 0x7e:
        switch (data_ov020_0228066c.replyValues[0]) {
        case 0:
            Ov020_RequestRandomDiscard(1 - effect->player, 1, 1);
            return 0;
        case 1:
            Ov020_RequestChooseEffectTarget(1 - effect->player, effect->id, 0);
            break;
        }
        return 0x7d;
    case 0x7d: {
        int target = data_ov020_0228066c.replyValues[0];

        Ov020_DestroySlot(effect, target & 0xff, (target >> 8) & 0xff);
        return 0;
    }
    }
    return 0;
}
