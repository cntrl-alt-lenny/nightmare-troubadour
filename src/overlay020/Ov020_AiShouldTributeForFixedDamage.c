typedef unsigned char u8;
typedef unsigned short u16;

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
    int lifePoints;
    u8 pad4[0x7cc - 4];
} UnkPlayer;

extern UnkPlayer gOv020_Duel[];
extern int Ov020_CountMonsters(int player);
extern int Ov020_AiFindPreferredTribute(int player, int forSummon);

int Ov020_AiShouldTributeForFixedDamage(Ov020Effect *effect) {
    int player = effect->player;

    if (gOv020_Duel[(1 - player) & 1].lifePoints <= Ov020_CountMonsters(player) * 500) {
        return 1;
    }
    return Ov020_AiFindPreferredTribute(player, 0) >= 0;
}
