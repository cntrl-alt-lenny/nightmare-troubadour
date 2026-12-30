typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 unk2_12 : 4;
    u8 pad4[0x10];
    u32 unk14_0 : 21;
    u32 target : 1;
    u32 unk14_22 : 10;
} Ov020Effect;

typedef struct {
    u8 pad0[0x9b0];
    int turnPlayer;
    u8 pad9b4[4];
    int phase;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;

int Ov020_CanActivateKuriboh(Ov020Effect *effect, Ov020Effect *previous) {
    int player;

    if (previous != 0) {
        return 0;
    }
    player = effect->player;
    if (player == data_ov020_0228204c.turnPlayer) {
        return 0;
    }
    if (data_ov020_0228204c.phase != 3) {
        return 0;
    }
    if (effect->event == 0xe) {
        return effect->target == player;
    }
    return 0;
}
