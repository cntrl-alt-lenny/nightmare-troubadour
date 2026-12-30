typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0x25b8];
    u16 unk25B8[0x60];
    int unk2678;
    u8 pad267C[0x54];
    int unk26D0;
} Unk_0225a858;

typedef struct {
    u8 pad0[0x678];
    int unk678;
    u8 pad67C[0x5c];
    u32 unk6D8_0 : 1;
    u32 unk6D8_1 : 1;
    u32 unk6D8_2 : 1;
} Ov000State;

extern Ov000State data_ov000_0225c858;
extern Unk_0225a858 data_ov000_0225a858;

void func_ov000_021bd0bc(int arg0, int arg1) {
    Unk_0225a858 *state = &data_ov000_0225a858;

    if (!data_ov000_0225c858.unk6D8_0) {
        return;
    }
    if (arg0 != state->unk26D0) {
        return;
    }
    state->unk25B8[state->unk2678++] = arg1;
}
