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
    Entry unk14F0[0x471];
    u32 unk26B4;
    u32 unk26B8;
    u32 unk26BC;
    u32 unk26C0;
} Unk_0225a858;

extern Unk_0225a858 data_ov000_0225a858;

extern int Card_IsRitualMonster(int id);

int func_ov000_021bcbd8(int id) {
    Unk_0225a858 *state = &data_ov000_0225a858;
    int total = 0;
    u32 i;

    switch (id) {
    case 0: {
        Entry *entries = state->unk0;

        for (i = 0; i < state->unk26B4; i++) {
            total += entries[i].unk0_19;
        }
        return total;
    }
    case 1: {
        Entry *entries = state->unk1090;

        for (i = 0; i < state->unk26B8; i++) {
            total += entries[i].unk0_19;
        }
        return total;
    }
    case 2: {
        Entry *entries = state->unk1400;

        for (i = 0; i < state->unk26BC; i++) {
            total += entries[i].unk0_19;
        }
        return total;
    }
    case 3: {
        Entry *entries = state->unk1090;

        for (i = 0; i < state->unk26B8; i++) {
            if (Card_IsRitualMonster(entries[i].unk0)) {
                total += entries[i].unk0_19;
            }
        }
        return total;
    }
    case 4: {
        Entry *entries = state->unk14F0;

        for (i = 0; i < state->unk26C0; i++) {
            total += entries[i].unk0_19;
        }
        return total;
    }
    }
    return 0;
}
