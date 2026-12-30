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
extern int Ov020_CountHandExceptSource(Ov020Effect *effect, int player);
extern int Ov020_CountFieldCardsIncludingBattle(int player);
extern int Ov020_CountActiveCards(int id);

int Ov020_CanActivateReversalQuiz(Ov020Effect *effect) {
    if (gOv020_Duel_DeckCount[effect->player & 1].unk0 == 0) {
        return 0;
    }
    if (Ov020_CountHandExceptSource(effect, effect->player) != 0 ||
            Ov020_CountFieldCardsIncludingBattle(effect->player) != 0) {
        if (Ov020_CountActiveCards(0x1332) > 0) {
            return 0;
        }
    }
    return 1;
}
