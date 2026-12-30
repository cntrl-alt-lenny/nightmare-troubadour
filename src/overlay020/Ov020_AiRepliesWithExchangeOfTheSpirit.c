typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
} Ov020Effect;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} Unk_Player;

extern Unk_Player gOv020_Duel_GraveCount[];
extern Unk_Player gOv020_Duel_DeckCount[];

extern int Ov020_CountInHand(int player, int cardId);
extern int Ov020_CountSlotMatches(int player, int cardId);

int Ov020_AiRepliesWithExchangeOfTheSpirit(Ov020Effect *effect) {
    int player = effect->player;
    int opponent = 1 - player;
    u32 count = gOv020_Duel_GraveCount[opponent & 1].unk0;

    if (count >= gOv020_Duel_DeckCount[opponent & 1].unk0) {
        return 0;
    }
    if (count >= gOv020_Duel_GraveCount[player & 1].unk0) {
        return 0;
    }
    if (count != 0) {
        if (Ov020_CountInHand(player, 0x12f9) != 0 ||
                Ov020_CountSlotMatches(effect->player, 0x12f9) != 0) {
            return 0;
        }
    }
    return 1;
}
