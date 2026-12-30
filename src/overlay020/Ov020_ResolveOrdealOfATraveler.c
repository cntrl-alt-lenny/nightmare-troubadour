#include "game/ov020_battle.h"
#include "game/ov020_chain_state.h"
#include "game/ov020_duel.h"
#include "game/ov020_player_fields.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
} Ov020EffectView;

typedef struct {
    u8 pad0[0x6c];
    u16 unk6c;
} Unk_02282a4c;

extern Unk_02282a4c data_ov020_02282a4c;

extern void Ov020_RequestRandomHandIndexOrRemoval(int player, int value);
extern void Ov020_RequestCardPrompt(int player, int effectId);
extern const char *func_ov020_021ed0c0(int id, int index);
extern void Ov020_FormatText(char *destination, int format, const char *replacement);
extern void Ov020_ShowPrompt(int player, const char *text);
extern void Ov020_QueueShowHandCard(int player, int copy);
extern int Card_IsMonster(int id);
extern u32 Card_GetType(int id);
extern int Ov020_ReturnSlotToHand(Ov020Effect *effect, int player, int slot);

int Ov020_ResolveOrdealOfATraveler(Ov020EffectView *effect) {
    char text[0x100];

    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (gOv020_HandCounts[effect->player & 1].value == 0) {
            return 0;
        }
        Ov020_RequestRandomHandIndexOrRemoval(effect->player, 0);
        return 0x7f;
    case 0x7f:
        gOv020_Chain.resolveValue = data_ov020_02282a4c.unk6c;
        Ov020_RequestCardPrompt(1 - effect->player, effect->id);
        return 0x7e;
    case 0x7e:
        Ov020_FormatText(text, 0x108, func_ov020_021ed0c0(effect->id, data_ov020_02282a4c.unk6c));
        Ov020_ShowPrompt(effect->player, text);
        return 0x7d;
    case 0x7d: {
        int id;
        int matches;

        Ov020_QueueShowHandCard(effect->player,
                gOv020_Duel.players[effect->player & 1].hand[gOv020_Chain.resolveValue].index * 2
                + gOv020_Duel.players[effect->player & 1].hand[gOv020_Chain.resolveValue].player);
        id = gOv020_Duel.players[effect->player & 1].hand[gOv020_Chain.resolveValue].id;
        matches = 0;
        switch (data_ov020_02282a4c.unk6c) {
        case 0:
            matches = Card_IsMonster(id);
            break;
        case 1:
            matches = Card_GetType(id) == 0x16;
            break;
        case 2:
            matches = Card_GetType(id) == 0x17;
            break;
        }
        if (!matches) {
            Ov020_ReturnSlotToHand((Ov020Effect *)effect, gOv020_Battle.player, gOv020_Battle.slot);
        }
        return 0;
    }
    }
    return 0;
}
