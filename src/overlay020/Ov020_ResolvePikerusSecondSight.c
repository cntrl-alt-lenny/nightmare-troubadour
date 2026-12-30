typedef unsigned short u16;
typedef unsigned char u8;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
} Ov020Effect;

typedef struct {
    char pad0[0x9b0];
    int turnPlayer;
} Ov020Turn;

extern Ov020Turn data_ov020_0228204c;
extern void Ov020_QueueAddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);

int Ov020_ResolvePikerusSecondSight(Ov020Effect *effect) {
    u8 countdown = (effect->player == data_ov020_0228204c.turnPlayer) + 2;

    Ov020_QueueAddPlayerEffect(1 - effect->player, effect->id, (u16)((countdown << 4) | 1), 0);
    return 0;
}
