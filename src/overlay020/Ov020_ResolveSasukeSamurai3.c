typedef unsigned char u8;
typedef unsigned short u16;

typedef struct Ov020Effect {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
} Ov020Effect;

typedef struct {
    int unk0;
    u8 pad4[0x7c8];
} UnkPlayer;

extern UnkPlayer data_ov020_02281058[];
extern int Ov020_QueueEffectDraw(int player, int count);

int Ov020_ResolveSasukeSamurai3(Ov020Effect *effect) {
    int player = 1 - effect->player;

    Ov020_QueueEffectDraw(player, 7 - data_ov020_02281058[player & 1].unk0);
    return 0;
}
