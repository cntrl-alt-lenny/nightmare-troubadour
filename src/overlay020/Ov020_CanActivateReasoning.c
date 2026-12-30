typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
} Ov020Effect;

typedef struct {
    int unk0;
    u8 pad4[0x7c8];
} Unk_Player;

extern Unk_Player data_ov020_0228105c[];

int Ov020_CanActivateReasoning(Ov020Effect *effect) {
    return data_ov020_0228105c[effect->player & 1].unk0 != 0;
}
