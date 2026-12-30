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

extern int Ov020_CountInGraveByExactId(int side, u32 id);
extern int Ov020_CountMonstersInHand(int player);

int Ov020_AiUsesMonsterReincarnation(Ov020Effect *effect) {
    if (Ov020_CountInGraveByExactId(effect->player, 0x1386) != 0) {
        return 1;
    }
    if (Ov020_CountInGraveByExactId(effect->player, 0x1387) != 0) {
        return 1;
    }
    return Ov020_CountMonstersInHand(effect->player) == 0;
}
