typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 unk2_12 : 2;
    u16 swapPlayer : 1;
} Ov020Effect;

typedef struct {
    int randomSeed;
    int localPlayer;
} Ov020DuelInfo;

typedef struct {
    u8 pad0[0xa3c];
    int unkA3C;
} Unk_0228204c;

extern Ov020DuelInfo gOv020_DuelInfo;
extern Unk_0228204c data_ov020_0228204c;
extern int Ov020_CanSpecialSummon(int player);
extern int Ov020_CountListableCards(int player, int card, int filter);

int Ov020_CanActivateFusionFromList(Ov020Effect *effect, Ov020Effect *previous) {
    int player = effect->player ^ effect->swapPlayer;

    if (Ov020_CanSpecialSummon(player) == 0) {
        return 0;
    }
    if (player == gOv020_DuelInfo.localPlayer) {
        data_ov020_0228204c.unkA3C = 14;
    }
    if (Ov020_CountListableCards(player, effect->id, 0) == 0) {
        return 0;
    }
    return 1;
}
