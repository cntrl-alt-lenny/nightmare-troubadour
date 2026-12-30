typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 cardId;
    u16 player : 1;
    u16 unk2_1 : 15;
    u16 unk4;
    u16 unk6;
    u16 unk8;
} Ov020Effect;

typedef struct {
    u8 pad0[0x10];
    int unk10;
    u8 pad14[0x2c];
    int unk40;
} Ov020AiState;

extern Ov020AiState data_ov020_0227f858;

int Ov020_AiRepliesWithGraverobber(Ov020Effect *effect, Ov020Effect *previous) {
    if (previous == 0) {
        return 0;
    }
    if (previous->player == effect->player) {
        return 0;
    }
    switch (previous->cardId) {
    case 0x1152:
        data_ov020_0227f858.unk10 = previous->unk8;
        return 1;
    }
    return 0;
}
