#include "game/ov020_chain_state.h"
#include "game/ov020_duel.h"
#include "game/ov020_player_types.h"
#include "game/ov020_turn_view.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 6;
    u16 category : 2;
    u16 unk2_e : 2;
    u8 pad4[4];
    u16 targets[1];
} Ov020EffectView;

typedef struct {
    u8 pad0[0x6c];
    u16 unk6c;
} Unk_02282a4c;

extern Unk_02282a4c data_ov020_02282a4c;

extern int Ov020_RunCanActivateTest(Ov020Effect *effect, Ov020Effect *context);
extern void Ov020_RequestRandomHandIndexOrRemoval(int player, int value);
extern void func_ov020_021b88fc(int text, int first, int second, int third, int fourth, u32 flags);
extern void Ov020_RequestCardPromptWithValue(int player, int effectId, int value);
extern void Ov020_QueueShowHandCard(int player, int copy);
extern int Card_IsMonster(int id);
extern u32 Card_GetType(int id);
extern void Ov020_DealEffectDamage(Ov020EffectView *effect, int side, int amount);

int Ov020_ResolveOminousFortunetelling(Ov020EffectView *effect, Ov020EffectView *context) {
    int result;
    int id;
    Ov020CardWord *card;

    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (Ov020_RunCanActivateTest((Ov020Effect *)effect, (Ov020Effect *)context) == 0) {
            return 0;
        }
        Ov020_RequestRandomHandIndexOrRemoval(1 - effect->player, 0);
        return 0x7f;
    case 0x7f:
        gOv020_Chain.targetIndex = data_ov020_02282a4c.unk6c;
        if (gOv020_PlayerTypes[effect->player] == 1) {
            data_ov020_0228204c.dialogResult = 0;
        } else {
            func_ov020_021b88fc(0x104, 0x1b8, 0x1b9, 0x1ba, 0, 0xf);
        }
        return 0x7e;
    case 0x7e:
        effect->targets[0] = data_ov020_0228204c.dialogResult;
        Ov020_RequestCardPromptWithValue(1 - effect->player, effect->id, data_ov020_0228204c.dialogResult);
        return 0x7d;
    case 0x7d:
        card = &gOv020_Duel.players[(1 - effect->player) & 1].hand[gOv020_Chain.targetIndex];
        Ov020_QueueShowHandCard(1 - effect->player, card->index * 2 + card->player);
        id = gOv020_Duel.players[(1 - effect->player) & 1].hand[gOv020_Chain.targetIndex].id;
        result = 0;
        switch (effect->targets[0]) {
        case 0:
            result = Card_IsMonster(id);
            break;
        case 1:
            result = Card_GetType(id) == 0x16;
            break;
        case 2:
            result = Card_GetType(id) == 0x17;
            break;
        }
        if (result) {
            Ov020_DealEffectDamage(effect, 1 - effect->player, 700);
        }
        return 0;
    }
    return 0;
}
