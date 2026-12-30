typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 unk2_14 : 2;
} Ov020Effect;

extern int Ov020_CountListableCards(int player, int card, int filter);
extern int Ov020_CountTributableMonstersExcept(int tributingPlayer, int excludeKey);
extern int Ov020_CanSpecialSummon(int player);

int func_ov020_021f88ac(Ov020Effect *effect) {
    if (Ov020_CountListableCards(effect->player, effect->id, 0) == 0) {
        return 0;
    }
    if (Ov020_CountTributableMonstersExcept(effect->player,
            (u16)((u8)effect->player | ((u8)effect->slot << 8))) == 0) {
        return 0;
    }
    return Ov020_CanSpecialSummon(effect->player) != 0;
}
