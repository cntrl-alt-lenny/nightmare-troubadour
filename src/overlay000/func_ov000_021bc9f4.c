typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 unk0 : 16;
    u32 unk0_16 : 3;
    u32 unk0_19 : 8;
    u32 unk0_27 : 5;
} Entry;

typedef struct {
    u8 pad0[0x1528];
    Entry unk1528[0x424];
    u16 unk25B8[0x60];
    u32 unk2678;
    u8 pad267C[0x54];
    int unk26D0;
    u32 unk26D4;
} Unk_0225a858;

typedef struct {
    u8 pad0[0x6d8];
    u32 unk6D8_0 : 1;
} Ov000State;

extern Ov000State data_ov000_0225c858;
extern Unk_0225a858 data_ov000_0225a858;

extern int Card_IsRitualMonster(int id);
extern int func_ov000_021bcd7c(void);
extern int func_ov000_021bcbd8(int id);

int func_ov000_021bc9f4(int id) {
    Unk_0225a858 *state = &data_ov000_0225a858;

    if (data_ov000_0225c858.unk6D8_0 && id == state->unk26D0) {
        if (id == 1) {
            u32 i;
            int total = 0;

            for (i = 0; i < state->unk26D4; i++) {
                if (!Card_IsRitualMonster(state->unk1528[i].unk0)) {
                    total += state->unk1528[i].unk0_19;
                }
            }
            for (i = 0; i < state->unk2678; i++) {
                if (!Card_IsRitualMonster(state->unk25B8[i])) {
                    total--;
                }
            }
            return total;
        } else if (id == 3) {
            u32 i;
            int total = 0;

            for (i = 0; i < state->unk26D4; i++) {
                if (Card_IsRitualMonster(state->unk1528[i].unk0)) {
                    total += state->unk1528[i].unk0_19;
                }
            }
            for (i = 0; i < state->unk2678; i++) {
                if (Card_IsRitualMonster(state->unk25B8[i])) {
                    total--;
                }
            }
            return total;
        } else {
            u32 i;
            int total = 0;

            for (i = 0; i < state->unk26D4; i++) {
                total += state->unk1528[i].unk0_19;
            }
            return total - state->unk2678;
        }
    }
    if (id == 1) {
        return func_ov000_021bcd7c();
    }
    return func_ov000_021bcbd8(id);
}
