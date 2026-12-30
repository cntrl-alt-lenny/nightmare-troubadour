typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 swapPlayer : 1;
    u16 startOK : 1;
} Ov020Effect;

typedef struct {
    u8 pad0[0x9b0];
    int turnPlayer;
} Ov020Duel;

extern Ov020Duel data_ov020_0228204c;

int Ov020_AiRepliesWithMaskOfRestrict(Ov020Effect *effect) {
    return data_ov020_0228204c.turnPlayer != effect->player;
}
