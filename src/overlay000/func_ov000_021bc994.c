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

int func_ov000_021bc994(int id) {
    Unk_0225a858 *state = &data_ov000_0225a858;

    switch (id) {
    case 0:
        return state->unk26B4;
    case 1:
        return state->unk26B8;
    case 2:
        return state->unk26BC;
    case 4:
        return state->unk26C0;
    }
    return 0;
}
