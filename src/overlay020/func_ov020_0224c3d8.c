typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 cardId;
    u16 player : 1;
    u16 unk2_1 : 15;
} Ov020Effect;

typedef struct {
    int unk0;
    u8 pad4[0x7c8];
} Unk_Player;

extern Unk_Player data_ov020_02281060[];
extern Unk_Player data_ov020_0228104c[];

int func_ov020_0224c3d8(Ov020Effect *effect) {
    int opponent = 1 - effect->player;
    int count = data_ov020_02281060[opponent & 1].unk0;

    if (count >= 10) {
        return 1;
    }
    return data_ov020_0228104c[opponent & 1].unk0 <= count * 100;
}
