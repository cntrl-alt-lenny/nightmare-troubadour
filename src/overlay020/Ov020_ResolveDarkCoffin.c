#include "game/ov020_chain_state.h"
#include "game/ov020_player_fields.h"

typedef struct {
    u8 pad0[0x6c];
    u16 unk6c;
} Unk_02282a4c;

extern Unk_02282a4c data_ov020_02282a4c;

extern int Ov020_CountMonsters(int player);
extern void Ov020_RequestCardPrompt(int player, int effectId);
extern const char *func_ov020_021ed0c0(int id, int index);
extern void Ov020_FormatText(char *destination, int format, const char *replacement);
extern void Ov020_ShowPrompt(int player, const char *text);
extern void Ov020_RequestRandomDiscard(int player, int opposingEffect, int count);
extern void Ov020_RequestChooseEffectTarget(int player, int effectId, int value);
extern int Ov020_DestroySlot(Ov020Effect *effect, int player, int slot);

int Ov020_ResolveDarkCoffin(Ov020Effect *effect) {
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
        Ov020_FormatText(text, 0x108, func_ov020_021ed0c0(effect->id, data_ov020_02282a4c.unk6c));
        Ov020_ShowPrompt(effect->player, text);
        return 0x7e;
    case 0x7e:
        switch (data_ov020_02282a4c.unk6c) {
        case 0:
            Ov020_RequestRandomDiscard(1 - effect->player, 1, 1);
            return 0;
        case 1:
            Ov020_RequestChooseEffectTarget(1 - effect->player, effect->id, 0);
            break;
        }
        return 0x7d;
    case 0x7d: {
        int target = data_ov020_02282a4c.unk6c;

        Ov020_DestroySlot(effect, target & 0xff, (target >> 8) & 0xff);
        return 0;
    }
    }
    return 0;
}
