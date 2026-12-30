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
    int lifePoints;
    char pad4[0x7c8];
} UnkPlayer;

extern UnkPlayer data_ov020_0228104c[];

int func_ov020_02254994(Ov020Effect *effect) {
    u32 side = effect->player;

    if (data_ov020_0228104c[(1 - side) & 1].lifePoints <= 500) {
        return 1;
    }
    return data_ov020_0228104c[side & 1].lifePoints > 1500;
}
