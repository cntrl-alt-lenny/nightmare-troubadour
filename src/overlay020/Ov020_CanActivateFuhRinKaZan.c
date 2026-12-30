typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 unk0;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 unk2_12 : 4;
} Ov020Effect;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} UnkCount;

extern UnkCount gOv020_HandCounts[];
extern UnkCount gOv020_Duel_DeckCount[];
extern int Ov020_CountFaceUpMonstersOfAttribute(int player, int attribute);
extern int Ov020_CountFieldCardsIncludingBattle(int player);

int Ov020_CanActivateFuhRinKaZan(Ov020Effect *effect) {
    if (Ov020_CountFaceUpMonstersOfAttribute(effect->player, 3) == 0 &&
        Ov020_CountFaceUpMonstersOfAttribute(1 - effect->player, 3) == 0) {
        return 0;
    }
    if (Ov020_CountFaceUpMonstersOfAttribute(effect->player, 4) == 0 &&
        Ov020_CountFaceUpMonstersOfAttribute(1 - effect->player, 4) == 0) {
        return 0;
    }
    if (Ov020_CountFaceUpMonstersOfAttribute(effect->player, 5) == 0 &&
        Ov020_CountFaceUpMonstersOfAttribute(1 - effect->player, 5) == 0) {
        return 0;
    }
    if (Ov020_CountFaceUpMonstersOfAttribute(effect->player, 6) == 0 &&
        Ov020_CountFaceUpMonstersOfAttribute(1 - effect->player, 6) == 0) {
        return 0;
    }
    if (Ov020_CountFieldCardsIncludingBattle(1 - effect->player) == 0 &&
        gOv020_HandCounts[(1 - effect->player) & 1].unk0 == 0 &&
        gOv020_Duel_DeckCount[effect->player & 1].unk0 < 2) {
        return 0;
    }
    return 1;
}
