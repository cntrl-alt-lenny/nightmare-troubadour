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

extern int Ov020_AiFindFallbackTribute(int player, int forSummon);
extern int Ov020_GetSlotAttack(int player, int slot);

int Ov020_AiUsesTributeDoll(Ov020Effect *effect) {
    int tribute = Ov020_AiFindFallbackTribute(effect->player, 0);

    if (tribute == -1) {
        return 0;
    }
    /* The low byte is passed as player and as slot. */
    return Ov020_GetSlotAttack(tribute & 0xff, tribute & 0xff) < 2400;
}
