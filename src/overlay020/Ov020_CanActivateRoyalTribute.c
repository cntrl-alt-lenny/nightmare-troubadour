typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
} Ov020Effect;

typedef struct {
    u32 count;
    u8 pad4[0x7c8];
} UnkCount;

extern UnkCount data_ov020_02281058[];
extern int Ov020_CountFaceUpCardsOf(int player, int id);
extern int Ov020_CountMonstersInHand(int player);

int Ov020_CanActivateRoyalTribute(Ov020Effect *effect) {
    if (Ov020_CountFaceUpCardsOf(effect->player, 0x159d) == 0) {
        return 0;
    }
    if (data_ov020_02281058[(1 - effect->player) & 1].count != 0) {
        return 1;
    }
    return Ov020_CountMonstersInHand(effect->player) != 0;
}
