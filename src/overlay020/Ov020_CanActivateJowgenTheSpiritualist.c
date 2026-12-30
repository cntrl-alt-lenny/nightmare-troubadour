typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 card;
    u16 player : 1;
} Ov020Effect;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} UnkCount;

extern UnkCount data_ov020_02281058[];
extern int Ov020_CountActiveCards(int id);

int Ov020_CanActivateJowgenTheSpiritualist(Ov020Effect *effect) {
    if (data_ov020_02281058[effect->player & 1].unk0 == 0) {
        return 0;
    }
    return Ov020_CountActiveCards(0x1332) <= 0;
}
