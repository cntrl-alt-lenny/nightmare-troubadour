typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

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
    u32 count;
    u8 pad4[0x7cc - 0x4];
} Unk_Player;

extern Unk_Player data_ov020_02281068[];

extern int Ov020_CountFaceUpCards(int cardId);

int Ov020_CanActivatePrimalSeed(Ov020Effect *effect) {
    if (data_ov020_02281068[effect->player & 1].count < 2) {
        return 0;
    }
    if (Ov020_CountFaceUpCards(0x16cb) != 0 || Ov020_CountFaceUpCards(0x16e4) != 0) {
        return 1;
    }
    return 0;
}
