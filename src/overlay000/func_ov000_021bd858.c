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
    u8 pad1090[0x1624];
    int unk26B4;
    u8 pad26B8[0x20];
    u32 unk26D8_0 : 1;
    u32 unk26D8_1 : 1;
    u32 unk26D8_2 : 1;
} Unk_0225a858;

typedef struct {
    u8 pad0[0x6b4];
    int unk6B4;
} Ov000State;

extern Ov000State data_ov000_0225c858;
extern Unk_0225a858 data_ov000_0225a858;

extern u32 Card_GetId(int index);
extern int func_020275d8(int id);

void func_ov000_021bd858(void) {
    int i;
    Unk_0225a858 *state = &data_ov000_0225a858;
    int id;
    int count;

    data_ov000_0225c858.unk6B4 = 0;
    for (i = 1; i < 0x434; i++) {
        id = Card_GetId(i);
        count = func_020275d8(id);
        if (count > 0) {
            state->unk0[state->unk26B4].unk0 = id;
            state->unk0[state->unk26B4].unk0_19 = count;
            state->unk0[state->unk26B4].unk0_16 = 0;
            state->unk26B4++;
        }
    }
    if (func_020275d8(0x1386) || func_020275d8(0x1387) || func_020275d8(0x1388)) {
        state->unk26D8_2 = 1;
    }
}
