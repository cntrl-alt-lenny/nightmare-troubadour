#include "game/ov020_chain_state.h"
#include "game/ov020_duel.h"
#include "game/ov020_player_fields.h"
#include "game/ov020_player_types.h"
#include "game/ov020_turn_view.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
    u8 pad4[4];
    u16 targets[3];
} Ov020EffectView;

extern int Ov020_ResolveReturnTargetToHand(Ov020Effect *effect, Ov020Effect *unusedPrevious);
extern void Ov020_OpenCardList(int player, int mode, int card, int filter);
extern void func_ov020_021b88fc(int text, int first, int second, int third, int fourth, u32 flags);
extern void Ov020_RequestCardPromptWithValue(int player, int effectId, int value);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);

int Ov020_ResolveDarkScorpionChickTheYellow(Ov020EffectView *effect, Ov020EffectView *previous) {
    switch (effect->targets[2]) {
    case 1:
        return Ov020_ResolveReturnTargetToHand((Ov020Effect *)effect, (Ov020Effect *)previous);
    case 2:
        switch (gOv020_Chain.resolveResult) {
        case 0x80:
            if (gOv020_Duel_DeckCount[(1 - effect->player) & 1].value == 0) {
                return 0;
            }
            if (gOv020_PlayerTypes[effect->player] != 1) {
                Ov020_OpenCardList(effect->player, 5, effect->id, 0);
            }
            return 0x7f;
        case 0x7f:
            if (gOv020_Duel_DeckCount[(1 - effect->player) & 1].value < 2) {
                return 0;
            }
            func_ov020_021b88fc(0x126, 0x1b6, 0x1b7, 0, 0, 15);
            return 0x7e;
        case 0x7e:
            gOv020_Chain.resolveValue = data_ov020_0228204c.dialogResult;
            Ov020_RequestCardPromptWithValue(1 - effect->player, effect->id,
                    gOv020_Chain.resolveValue + 3);
            return 0x7d;
        case 0x7d:
            if (gOv020_Chain.resolveValue != 0) {
                int player = 1 - effect->player;
                Ov020_QueueCommand((player ? 0x8000 : 0) | 0x55, 0xd,
                        gOv020_Duel.players[player & 1].deck[0].index * 2 +
                                gOv020_Duel.players[player & 1].deck[0].player, 1);
            }
            return 0;
        }
    }
    return 0;
}
