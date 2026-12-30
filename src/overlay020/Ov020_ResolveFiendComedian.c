#include "game/ov020_chain_state.h"
#include "game/ov020_duel.h"
#include "game/ov020_player_fields.h"
#include "game/ov020_player_types.h"
#include "game/ov020_turn_view.h"

typedef struct {
    u8 pad0[0x6c];
    u16 replyValues[2];
} Unk_02282a4c;

extern Unk_02282a4c data_ov020_02282a4c;
extern int Ov020_AskForCoinChoice(int text);
extern void Ov020_RequestCoinToss(int player, int slot, int count, int prediction);
extern void Ov020_BeginEventGroup(void);
extern void func_ov020_021d4874(int player, Ov020CardWord *card, int opposing);
extern void Ov020_SendDeckTopToGrave(int player, int count, int opposingEffect);
extern void Ov020_EndEventGroup(void);

int Ov020_ResolveFiendComedian(Ov020Effect *effect, Ov020Effect *previous) {
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (func_ov020_0222b798(effect, previous) == 0) {
            return 0;
        }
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
        Ov020_BeginEventGroup();
        return 0x7d;
    case 0x7d:
        if (data_ov020_02282a4c.replyValues[1] != 0) {
            int side = 1 - effect->player;
            int count = gOv020_Duel_GraveCount[side & 1].value;
            if (count != 0) {
                func_ov020_021d4874(side, &gOv020_Duel.players[side & 1].grave[count - 1], 1);
                return 0x7d;
            }
        } else {
            int side = effect->player;
            Ov020_SendDeckTopToGrave(side, gOv020_Duel_GraveCount[(1 - side) & 1].value, 0);
        }
        return 0x7c;
    case 0x7c:
        Ov020_EndEventGroup();
        return 0;
    }
    return 0;
}
