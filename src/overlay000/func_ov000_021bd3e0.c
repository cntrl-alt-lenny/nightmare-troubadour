typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 unk0 : 16;
    u32 unk0_16 : 3;
    u32 unk0_19 : 8;
    u32 unk0_27 : 3;
    u32 unk0_30 : 2;
} Entry;

typedef struct {
    Entry unk0[0x424];
    Entry unk1090[0xdc];
    Entry unk1400[0x3c];
} Unk_0225a858;

typedef struct {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u16 unkC[0x50];
    u16 unkAC[0xf];
    u16 unkCA[0xf];
} Deck;

typedef struct {
    u8 pad0[0x18];
    Deck unk18;
} Unk_021bd3e0;

extern Unk_0225a858 data_ov000_0225a858;

extern int func_02007610(void);
extern void func_ov000_021bd7e8(void);
extern int func_ov000_021bc7e0(int id, int card);
extern int func_ov000_021bbe7c(int from, int id, int to);
extern void func_ov000_021bc064(int id, int card, int count);
extern int func_02027604(int id);
extern int func_ov000_021bc864(int id, int card);
extern int func_ov000_021bbbac(int arg0, int card);
extern void func_ov000_021bb868(int index);

void func_ov000_021bd3e0(Unk_021bd3e0 *arg0, int arg1) {
    Unk_0225a858 *state = &data_ov000_0225a858;
    int flag = func_02007610();

    func_ov000_021bd7e8();
    switch (arg1) {
    case 0: {
        Deck *deck = &arg0->unk18;
        u32 i;

        for (i = 0; i < deck->unk0; i++) {
            u16 card = deck->unkC[i];

            if (func_ov000_021bc7e0(0, card) != 0) {
                func_ov000_021bbe7c(0, card, 1);
            }
        }
        for (i = 0; i < deck->unk8; i++) {
            u16 card = deck->unkCA[i];

            if (func_ov000_021bc7e0(0, card) != 0) {
                func_ov000_021bbe7c(0, card, 1);
            }
        }
        for (i = 0; i < deck->unk4; i++) {
            u16 card = deck->unkAC[i];

            if (func_ov000_021bc7e0(0, card) != 0) {
                func_ov000_021bbe7c(0, card, 2);
            }
        }
        return;
    }
    case 1: {
        Deck *deck = &arg0->unk18;
        u32 i;

        for (i = 0; i < deck->unk0; i++) {
            u16 card = deck->unkC[i];

            func_ov000_021bc064(1, card, 1);
            if (func_ov000_021bc7e0(0, card) == 0 || (flag == 0 && func_02027604(card) == 0)) {
                state->unk1090[func_ov000_021bc864(1, card)].unk0_27 =
                    state->unk1090[func_ov000_021bc864(1, card)].unk0_27 + 1;
            } else {
                func_ov000_021bbbac(0, card);
            }
        }
        for (i = 0; i < deck->unk8; i++) {
            u16 card = deck->unkCA[i];

            func_ov000_021bc064(1, card, 1);
            if (func_ov000_021bc7e0(0, card) == 0 || (flag == 0 && func_02027604(card) == 0)) {
                state->unk1090[func_ov000_021bc864(1, card)].unk0_27 =
                    state->unk1090[func_ov000_021bc864(1, card)].unk0_27 + 1;
            } else {
                func_ov000_021bbbac(0, card);
            }
        }
        for (i = 0; i < deck->unk4; i++) {
            u16 card = deck->unkAC[i];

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
