typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u32 unk0 : 16;
    u32 unk0_16 : 3;
    u32 unk0_19 : 8;
    u32 unk0_27 : 5;
} Entry;

typedef struct {
    Entry unk0[0x424];
    Entry unk1090[0xdc];
    Entry unk1400[0x3c];
    u8 pad14F0[0x11c4];
    int unk26B4;
    int unk26B8;
    int unk26BC;
    u8 pad26C0[0x18];
    u32 unk26D8_0 : 1;
    u32 unk26D8_1 : 1;
    u32 unk26D8_2 : 1;
} Unk_0225a858;

extern Unk_0225a858 data_ov000_0225a858;

/* returns the result of its tail call, which is tested below */
extern int func_02007610(void);
extern Entry *func_ov000_021bc80c(int id, int card);
extern int func_02027604(int id);

void func_ov000_021bc064(int id, int card, int count) {
    Unk_0225a858 *state = &data_ov000_0225a858;
    int flag = func_02007610();
    Entry *entry;

    if (count == 0) {
        return;
    }
    entry = func_ov000_021bc80c(id, card);
    if (entry != 0) {
        entry->unk0_19++;
        return;
    }
    switch (id) {
    case 0:
        state->unk0[state->unk26B4].unk0 = card;
        state->unk0[state->unk26B4].unk0_19 = count;
        state->unk0[state->unk26B4].unk0_16 = id;
        state->unk26B4++;
        return;
    case 1:
        if (flag != 0 && func_02027604(card) == 0) {
            state->unk26D8_1 = 1;
        }
        state->unk1090[state->unk26B8].unk0 = card;
        state->unk1090[state->unk26B8].unk0_19 = count;
        state->unk1090[state->unk26B8].unk0_16 = id;
        state->unk26B8++;
        return;
    case 2:
        if (flag != 0 && func_02027604(card) == 0) {
            state->unk26D8_1 = 1;
        }
        state->unk1400[state->unk26BC].unk0 = card;
        state->unk1400[state->unk26BC].unk0_19 = count;
        state->unk1400[state->unk26BC].unk0_16 = id;
        state->unk26BC++;
        return;
    }
}
