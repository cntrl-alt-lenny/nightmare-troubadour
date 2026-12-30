typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u32 unk0 : 16;
    u32 unk0_16 : 3;
    u32 unk0_19 : 8;
    u32 unk0_27 : 5;
} Entry;

typedef struct {
    u8 pad0[0x26b8];
    u32 unk26B8;
} Unk_0225a858;

typedef struct {
    u8 pad0[0x6b8];
    u32 unk6B8;
} Ov000State;

extern Ov000State data_ov000_0225c858;
extern Unk_0225a858 data_ov000_0225a858;
extern Entry data_ov000_0225b8e8[];

extern int Card_IsRitualMonster(int id);

int func_ov000_021bcd7c(void) {
    Unk_0225a858 *state = &data_ov000_0225a858;
    u32 i;
    int total = 0;
    Entry *entries = data_ov000_0225b8e8;

    i = 0;
    if (i < data_ov000_0225c858.unk6B8) {
        do {
            if (!Card_IsRitualMonster(entries[i].unk0)) {
                total += entries[i].unk0_19;
            }
            i++;
        } while (i < state->unk26B8);
    }
    return total;
}
