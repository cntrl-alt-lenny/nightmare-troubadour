#include "game/ov020_duel.h"
#include "game/ov020_battle.h"
#include "game/ov020_chain_state.h"
#include "game/ov020_player_types.h"
#include "game/ov020_turn_view.h"

typedef struct {
    u8 pad0[0x6c];
    u16 replyValues[2];
} Unk_02282a4c;

extern Unk_02282a4c data_ov020_02282a4c;
extern int Ov020_AskForCoinChoice(int text);
extern void Ov020_RequestCoinToss(int player, int slot, int count, int prediction);
extern int Ov020_DestroySlot(Ov020Effect *effect, int player, int slot);

int Ov020_ResolveSasukeSamurai4(Ov020Effect *effect) {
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
        if (data_ov020_02282a4c.replyValues[1] != 0) {
            if (gOv020_Battle.player == effect->player && gOv020_Battle.slot == effect->slot) {
                Ov020_DestroySlot(effect, gOv020_Battle.other, gOv020_Battle.otherSlot);
            } else {
                Ov020_DestroySlot(effect, gOv020_Battle.player, gOv020_Battle.slot);
            }
        }
        return 0;
    }
    return 0;
}
