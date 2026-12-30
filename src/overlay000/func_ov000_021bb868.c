typedef unsigned char u8;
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
    Entry unk1090[0x6e];
    Entry unk1248[0x6e];
    Entry unk1400[0x1e];
    Entry unk1478[0x1e];
    Entry unk14F0[7];
    Entry unk150C[0x46a];
    u32 unk26B4;
    u32 unk26B8;
    u32 unk26BC;
    u32 unk26C0;
    u32 unk26C4;
    u32 unk26C8;
    u32 unk26CC;
} Unk_0225a858;

extern Unk_0225a858 data_ov000_0225a858;

void func_ov000_021bb868(int index) {
    Unk_0225a858 *state = &data_ov000_0225a858;

    switch (index) {
    case 0:
        break;
    case 1: {
        Entry *src = state->unk1090;
        Entry *dst = state->unk1248;
        u32 j;
        u32 i;

        state->unk26C4 = 0;
        for (i = 0; i < state->unk26B8; i++, src++) {
            for (j = 0; j < src->unk0_19; j++) {
                Entry *entry = &dst[state->unk26C4];

                entry->unk0 = src->unk0;
                entry->unk0_19 = 1;
                if (src->unk0_19 - src->unk0_27 - j == 0) {
                    entry->unk0_27 = 1;
                }
                entry->unk0_16 = index;
                state->unk26C4++;
            }
        }
        return;
    }
    case 2: {
        Entry *src = state->unk1400;
        Entry *dst = state->unk1478;
        u32 j;
        u32 i;

        state->unk26C8 = 0;
        for (i = 0; i < state->unk26BC; i++, src++) {
            for (j = 0; j < src->unk0_19; j++) {
                Entry *entry = &dst[state->unk26C8];

                entry->unk0 = src->unk0;
                entry->unk0_19 = 1;
                entry->unk0_16 = index;
                if (src->unk0_19 - src->unk0_27 - j == 0) {
                    entry->unk0_27 = 1;
                }
                state->unk26C8++;
            }
        }
        return;
    }
    case 4: {
        Entry *src = state->unk14F0;
        Entry *dst = state->unk150C;
        u32 j;
        u32 i;

        state->unk26CC = 0;
        for (i = 0; i < state->unk26C0; i++, src++) {
            for (j = 0; j < src->unk0_19; j++) {
                Entry *entry = &dst[state->unk26CC];

                entry->unk0 = src->unk0;
                entry->unk0_19 = 1;
                entry->unk0_16 = index;
                if (src->unk0_19 - src->unk0_27 - j == 0) {
                    entry->unk0_27 = 1;
                }
                state->unk26CC++;
            }
        }
        return;
    }
    }
}
