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
    u32 unk0;
    u8 pad4[0x7c8];
} Unk_Player;

extern Unk_Player gOv020_Duel_DeckCount[];

extern int Ov020_CanActivateSpecialSummonWithFreeZone(Ov020Effect *effect, Ov020Effect *unusedContext);
extern int Ov020_CountFaceUpCards(int cardId);
extern int Ov020_CountListableCards(int player, int card, int filter);

int Ov020_CanActivateElegantEgotist(Ov020Effect *effect, Ov020Effect *context) {
    int count = 0;

    if (Ov020_CanActivateSpecialSummonWithFreeZone(effect, context) == 0) {
        return 0;
    }
    count += Ov020_CountFaceUpCards(0xfe4);
    if (count == 0) {
        return 0;
    }
    if (gOv020_Duel_DeckCount[effect->player & 1].unk0 == 0) {
        if (Ov020_CountListableCards(effect->player, effect->id, 0) == 0) {
            return 0;
        }
    }
    return 1;
}
