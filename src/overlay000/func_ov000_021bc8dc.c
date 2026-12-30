typedef unsigned char u8;

typedef struct {
    u8 pad0[0x26b4];
    int unk26B4;
    int unk26B8;
    int unk26BC;
    int unk26C0;
    int unk26C4;
    int unk26C8;
    int unk26CC;
} Unk_0225a858;

extern Unk_0225a858 data_ov000_0225a858;

void func_ov000_021bc8dc(int id, int count) {
    Unk_0225a858 *state = &data_ov000_0225a858;

    switch (id) {
    case 0:
        state->unk26B4 = count;
        break;
    case 1:
        state->unk26B8 = count;
        break;
    case 2:
        state->unk26BC = count;
        break;
    case 4:
        state->unk26C0 = count;
        break;
    }
}
