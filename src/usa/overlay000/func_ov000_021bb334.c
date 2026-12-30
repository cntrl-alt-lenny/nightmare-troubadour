#include "../game/ov000_shared.h"
#include "../game/named_deck.h"

extern int func_02007534(void);
extern void func_ov000_021bb73c(void);
extern int func_ov000_021ba734(int id, int card);
extern int func_ov000_021b9dd0(int from, int id, int to);
extern void func_ov000_021b9fb8(int id, int card, int count);
extern int func_0202745c(int id);
extern int func_ov000_021ba7b8(int id, int card);
extern int func_ov000_021b9b00(int arg0, int card);
extern void func_ov000_021b97bc(int index);

void func_ov000_021bb334(NamedDeck *arg0, int arg1) {
    Ov000_0225a858 *state = &data_ov000_022718b8;
    int flag = func_02007534();

    func_ov000_021bb73c();
    switch (arg1) {
    case 0: {
        DeckCards *deck = &arg0->deck;
        u32 i;

        for (i = 0; i < deck->count; i++) {
            u16 card = deck->cards[i];

            if (func_ov000_021ba734(0, card) != 0) {
                func_ov000_021b9dd0(0, card, 1);
            }
        }
        for (i = 0; i < deck->fusionCount; i++) {
            u16 card = deck->fusion[i];

            if (func_ov000_021ba734(0, card) != 0) {
                func_ov000_021b9dd0(0, card, 1);
            }
        }
        for (i = 0; i < deck->sideCount; i++) {
            u16 card = deck->side[i];

            if (func_ov000_021ba734(0, card) != 0) {
                func_ov000_021b9dd0(0, card, 2);
            }
        }
        return;
    }
    case 1: {
        DeckCards *deck = &arg0->deck;
        u32 i;

        for (i = 0; i < deck->count; i++) {
            u16 card = deck->cards[i];

            func_ov000_021b9fb8(1, card, 1);
            if (func_ov000_021ba734(0, card) == 0 || (flag == 0 && func_0202745c(card) == 0)) {
                state->unk1090[func_ov000_021ba7b8(1, card)].unk0_27 =
                    state->unk1090[func_ov000_021ba7b8(1, card)].unk0_27 + 1;
            } else {
                func_ov000_021b9b00(0, card);
            }
        }
        for (i = 0; i < deck->fusionCount; i++) {
            u16 card = deck->fusion[i];

            func_ov000_021b9fb8(1, card, 1);
            if (func_ov000_021ba734(0, card) == 0 || (flag == 0 && func_0202745c(card) == 0)) {
                state->unk1090[func_ov000_021ba7b8(1, card)].unk0_27 =
                    state->unk1090[func_ov000_021ba7b8(1, card)].unk0_27 + 1;
            } else {
                func_ov000_021b9b00(0, card);
            }
        }
        for (i = 0; i < deck->sideCount; i++) {
            u16 card = deck->side[i];

            func_ov000_021b9fb8(2, card, 1);
            if (func_ov000_021ba734(0, card) == 0 || (flag == 0 && func_0202745c(card) == 0)) {
                state->unk1400[func_ov000_021ba7b8(2, card)].unk0_27 =
                    state->unk1400[func_ov000_021ba7b8(2, card)].unk0_27 + 1;
            } else {
                func_ov000_021b9b00(0, card);
            }
        }
        func_ov000_021b97bc(1);
        func_ov000_021b97bc(2);
        return;
    }
    }
}
