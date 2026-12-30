#include "game/ov020_effect.h"
#include "game/ov020_card_word.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 swapPlayer : 1;
    u16 startOK : 1;
    u16 unk4_0 : 13;
    u16 targetCount : 3;
    u16 choiceCount : 3;
    u16 unk6_3 : 13;
    u16 targets[6];
} Ov020EffectView;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} Ov020CardWordView;

typedef struct {
    char pad0[0x4b0];
    int choiceState;
} UnkState;

extern UnkState data_ov020_02280274;

extern int Ov020_CountListableCards(int player, int card, int filter);
extern void func_ov020_021b8a00(int player, int text);
extern void func_ov020_021b9ef0(int player, int mode, int card, int filter);
extern Ov020CardWord *Ov020_GetChosenListCard(void);
extern int func_ov020_021b9e3c(void);
extern void func_ov020_021d45b4(int player, int area, int value);

int Ov020_ChooseListTarget(Ov020Effect *record, Ov020Effect *unusedPrevious) {
    Ov020EffectView *effect = (Ov020EffectView *)record;
    int player = effect->player ^ effect->swapPlayer;
    int filter = func_ov020_0221e0b8((Ov020Effect *)effect);

    switch (data_ov020_02280274.choiceState) {
    case 0:
        effect->targetCount = 0;
        effect->choiceCount = effect->targetCount;
        if (Ov020_CountListableCards(player, effect->id, filter) == 0) {
            return 1;
        }
        func_ov020_021b8a00(player, 0x5e);
        data_ov020_02280274.choiceState++;
        return 0;
    case 1:
        func_ov020_021b9ef0(player, 6, effect->id, filter);
        data_ov020_02280274.choiceState++;
        return 0;
    case 2: {
        Ov020CardWordView *chosen = (Ov020CardWordView *)Ov020_GetChosenListCard();
        int area = func_ov020_021b9e3c();
        Ov020CardWordView *ownerWord = (Ov020CardWordView *)Ov020_GetChosenListCard();
        Ov020CardWordView *indexWord = (Ov020CardWordView *)Ov020_GetChosenListCard();

        func_ov020_021d45b4(chosen->player, area, ownerWord->player + indexWord->index * 2);
        ownerWord = (Ov020CardWordView *)Ov020_GetChosenListCard();
        indexWord = (Ov020CardWordView *)Ov020_GetChosenListCard();
        Ov020_AppendEffectChoice((Ov020Effect *)effect, ownerWord->player + indexWord->index * 2);
        break;
    }
    }
    return 1;
}
