#include "game/ov020_card_word.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 6;
    u16 category : 2;
    u16 swapPlayer : 1;
    u16 unk2_15 : 1;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} Ov020CardWordView;

typedef struct {
    char pad0[0x4a0];
    int unk4a0;
} UnkState;

extern UnkState data_ov020_02280274;

extern void Ov020_QueueAddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);
extern void func_ov020_021b8a00(int player, int text);
extern int Ov020_CountListableCards(int player, int card, int filter);
extern void func_ov020_021b9ef0(int player, int mode, int card, int filter);
extern Ov020CardWord *Ov020_GetChosenListCard(void);
extern void func_ov020_021d53cc(int player, int copy, int flag);
extern int func_ov020_021d4b3c(Ov020Effect *effect, int player, Ov020CardWordView *card);

int Ov020_ResolveChooseGraveRecoveryOrReturn(Ov020Effect *effect) {
    int player;
    Ov020CardWordView *row;

    if (effect->category != 2) {
        player = effect->player ^ effect->swapPlayer;
        Ov020_QueueAddPlayerEffect(player, effect->id, 1, 0);
        func_ov020_021b8a00(player, 0x9c);
        return 0;
    }
    switch (data_ov020_02280274.unk4a0) {
    case 0x80:
        if (Ov020_CountListableCards(effect->player, effect->id, 0) == 0) {
            return 0;
        }
        switch (effect->id) {
        case 0x1449:
        case 0x144c:
            func_ov020_021b8a00(effect->player, 0x4c);
            break;
        case 0x1452:
            func_ov020_021b8a00(effect->player, 0x4e);
            break;
        case 0x1457:
            func_ov020_021b8a00(effect->player, 0x4d);
            break;
        }
        return 0x7f;
    case 0x7f:
        func_ov020_021b9ef0(effect->player, 6, effect->id, 0);
        return 0x7e;
    case 0x7e:
        switch (effect->id) {
        case 0x1449:
            row = (Ov020CardWordView *)Ov020_GetChosenListCard();
            func_ov020_021d53cc(effect->player, row->player + ((Ov020CardWordView *)Ov020_GetChosenListCard())->index * 2, 1);
            break;
        case 0x144c:
        case 0x1452:
            row = (Ov020CardWordView *)Ov020_GetChosenListCard();
            func_ov020_021d53cc(effect->player, row->player + ((Ov020CardWordView *)Ov020_GetChosenListCard())->index * 2, 0);
            break;
        case 0x1457:
            func_ov020_021d4b3c(effect, effect->player, (Ov020CardWordView *)Ov020_GetChosenListCard());
            break;
        }
        return 0;
    }
    return 0;
}
