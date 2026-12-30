typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 unk0;
    u16 unk2_0 : 1;
    u16 unk2_1 : 15;
} UnkCard;

typedef struct {
    int unk0;
    u8 pad4[0x7c8];
} UnkPlayer;

extern UnkPlayer data_ov020_02281058[];
extern int Ov020_QueueEffectDraw(int player, int count);

int Ov020_ResolveSasukeSamurai3(UnkCard *card) {
    int player = 1 - card->unk2_0;

    Ov020_QueueEffectDraw(player, 7 - data_ov020_02281058[player & 1].unk0);
    return 0;
}
