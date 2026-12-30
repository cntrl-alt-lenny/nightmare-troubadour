#include "game/ov000_shared.h"
#include "game/named_deck.h"

extern int func_02007610(void);
extern void func_ov000_021bd7e8(void);
extern int func_ov000_021bc7e0(int id, int card);
extern int func_ov000_021bbe7c(int from, int id, int to);
extern void func_ov000_021bc064(int id, int card, int count);
extern int func_02027604(int id);
extern int func_ov000_021bc864(int id, int card);
extern int func_ov000_021bbbac(int arg0, int card);
extern void func_ov000_021bb868(int index);

void func_ov000_021bd3e0(NamedDeck *arg0, int arg1) {
    Ov000_0225a858 *state = &data_ov000_0225a858;
    int flag = func_02007610();

    func_ov000_021bd7e8();
    switch (arg1) {
    case 0: {
        DeckCards *deck = &arg0->deck;
        u32 i;

        for (i = 0; i < deck->count; i++) {
            u16 card = deck->cards[i];

            if (func_ov000_021bc7e0(0, card) != 0) {
                func_ov000_021bbe7c(0, card, 1);
            }
        }
        for (i = 0; i < deck->fusionCount; i++) {
            u16 card = deck->fusion[i];

            if (func_ov000_021bc7e0(0, card) != 0) {
                func_ov000_021bbe7c(0, card, 1);
            }
        }
        for (i = 0; i < deck->sideCount; i++) {
            u16 card = deck->side[i];

            if (func_ov000_021bc7e0(0, card) != 0) {
                func_ov000_021bbe7c(0, card, 2);
            }
        }
        return;
    }
    case 1: {
        DeckCards *deck = &arg0->deck;
        u32 i;

        for (i = 0; i < deck->count; i++) {
            u16 card = deck->cards[i];

            func_ov000_021bc064(1, card, 1);
            if (func_ov000_021bc7e0(0, card) == 0 || (flag == 0 && func_02027604(card) == 0)) {
                state->unk1090[func_ov000_021bc864(1, card)].unk0_27 =
                    state->unk1090[func_ov000_021bc864(1, card)].unk0_27 + 1;
            } else {
                func_ov000_021bbbac(0, card);
            }
        }
        for (i = 0; i < deck->fusionCount; i++) {
            u16 card = deck->fusion[i];

            func_ov000_021bc064(1, card, 1);
            if (func_ov000_021bc7e0(0, card) == 0 || (flag == 0 && func_02027604(card) == 0)) {
                state->unk1090[func_ov000_021bc864(1, card)].unk0_27 =
                    state->unk1090[func_ov000_021bc864(1, card)].unk0_27 + 1;
            } else {
                func_ov000_021bbbac(0, card);
            }
        }
        for (i = 0; i < deck->sideCount; i++) {
            u16 card = deck->side[i];

            func_ov000_021bc064(2, card, 1);
            if (func_ov000_021bc7e0(0, card) == 0 || (flag == 0 && func_02027604(card) == 0)) {
                state->unk1400[func_ov000_021bc864(2, card)].unk0_27 =
                    state->unk1400[func_ov000_021bc864(2, card)].unk0_27 + 1;
            } else {
                func_ov000_021bbbac(0, card);
            }
        }
        func_ov000_021bb868(1);
        func_ov000_021bb868(2);
        return;
    }
    }
}
