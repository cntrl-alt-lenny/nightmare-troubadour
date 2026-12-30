#include "game/ov020_card_word.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_e : 8;
    u32 index : 7;
    u32 unk0_1d : 3;
} Ov020CardWordView;

typedef struct {
    u8 pad0[0xa04];
    int dialogResult;
} Unk_0228204c;

typedef struct {
    u8 pad0[0x4a0];
    int resolveResult;
    int targetIndex;
} UnkState;

extern UnkState data_ov020_02280274;
extern int gOv020_PlayerTypes[];
extern Unk_0228204c data_ov020_0228204c;

extern int Ov020_CountListableCards(int player, int card, int filter);
extern void func_ov020_021b8a00(int player, int text);
extern void func_ov020_021b9ef0(int player, int mode, int card, int filter);
extern Ov020CardWord *Ov020_GetChosenListCard(void);
extern void Ov020_RequestCardListChoice(int player, int effectId, int value);
extern int Ov020_CountFaceUpCards(int cardId);
extern int Ov020_AskYesNo(int text);
extern int func_ov020_021d46c0(int player, Ov020CardWordView *card);
extern void Ov020_QueueDeckShuffle(int player);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void func_ov020_021dadcc(int player);
extern void Ov020_QueueWait(int threshold);
extern void func_ov020_02238da8(int player);

int Ov020_ResolveChooseDeckTopOrHand(Ov020Effect *effect) {
    switch (data_ov020_02280274.resolveResult) {
    case 0x80:
        if (Ov020_CountListableCards(effect->player, effect->id, 0) == 0) {
            func_ov020_021b8a00(effect->player, 0xd);
            return 0x78;
        }
        func_ov020_021b8a00(effect->player, 0x5e);
        return 0x7f;
    case 0x7f:
        func_ov020_021b9ef0(effect->player, 6, effect->id, 0);
        return 0x7e;
    case 0x7e:
        Ov020_RequestCardListChoice(1 - effect->player, effect->id, ((Ov020CardWordView *)Ov020_GetChosenListCard())->id);
        return 0x7d;
    case 0x7d:
        if (Ov020_CountFaceUpCards(0x159d) != 0) {
            if (gOv020_PlayerTypes[effect->player] == 1) {
                data_ov020_0228204c.dialogResult = 1;
            } else {
                Ov020_AskYesNo(0x131);
            }
        } else {
            data_ov020_0228204c.dialogResult = 0;
        }
        return 0x7c;
    case 0x7c:
        if (data_ov020_0228204c.dialogResult != 0) {
            func_ov020_021d46c0(effect->player, (Ov020CardWordView *)Ov020_GetChosenListCard());
        } else {
            int playerBit;
            Ov020CardWordView *card;

            Ov020_QueueDeckShuffle(effect->player);
            playerBit = effect->player ? 0x8000 : 0;
            card = (Ov020CardWordView *)Ov020_GetChosenListCard();
            Ov020_QueueCommand(playerBit | 0x55, 0xd, ((Ov020CardWordView *)Ov020_GetChosenListCard())->index * 2 + card->player, 0);
            func_ov020_021dadcc(effect->player);
            Ov020_QueueWait(0x1e);
            func_ov020_021dadcc(effect->player);
            return 0;
        }
        return 0x64;
    case 0x78:
        func_ov020_02238da8(1 - effect->player);
        return 0x64;
    case 0x64:
        Ov020_QueueDeckShuffle(effect->player);
        return 1;
    }
    return 0;
}
