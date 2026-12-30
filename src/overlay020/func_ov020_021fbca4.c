typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 13;
    u16 swapPlayer : 1;
    u16 unk2_15 : 1;
} Ov020Effect;

typedef struct {
    char pad0[0x484];
    Ov020Effect *effect;
} Ov020Chain;

extern Ov020Chain data_ov020_02280274;
extern int Ov020_CountListableCards(int player, int card, int filter);

int func_ov020_021fbca4(int player, int area, int filter) {
    Ov020Effect *effect = data_ov020_02280274.effect;

    if (player == (effect->player ^ effect->swapPlayer) && area == 11) {
        if (Ov020_CountListableCards(player, effect->id, filter) != 0) {
            return 0x800;
        }
    }
    return 0;
}
