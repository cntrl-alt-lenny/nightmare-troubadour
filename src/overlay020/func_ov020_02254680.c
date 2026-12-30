typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 6;
    u16 category : 2;
    u16 unk2_14 : 2;
} Ov020Effect;

typedef struct {
    int lifePoints;
    char pad4[0x7c8];
} UnkPlayer;

extern UnkPlayer data_ov020_0228104c[];
extern int func_ov020_021bdaa4(int player, int slot);
extern int func_ov020_021c45c8(int player, int cardId);

int func_ov020_02254680(Ov020Effect *effect) {
    int count;

    if (effect->category == 0) {
        return 1;
    }
    count = func_ov020_021bdaa4(effect->player, effect->slot);
    if (data_ov020_0228104c[(1 - effect->player) & 1].lifePoints <= count * 1000) {
        return 1;
    }
    if (func_ov020_021c45c8(effect->player, effect->id) > 1 && count >= 2) {
        return 1;
    }
    return 0;
}
