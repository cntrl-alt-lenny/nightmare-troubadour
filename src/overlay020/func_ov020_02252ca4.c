typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} UnkCard;

typedef struct {
    int lifePoints;
    char pad4[8];
    u32 handCount;
    char pad10[0x148];
    UnkCard hand[0x19d];
} UnkPlayer;

typedef struct {
    u32 count;
    char pad4[0x7c8];
} UnkCount;

extern UnkPlayer data_ov020_0228104c[];
extern UnkCount data_ov020_02281058[];
extern int Ov020_AiCompareBoards(int player);
extern int func_ov020_02246d1c(int player, int level, int cardId);

int func_ov020_02252ca4(Ov020Effect *effect) {
    u32 i;
    u32 count;

    if (Ov020_AiCompareBoards(effect->player) >= 0) {
        return 0;
    }
    count = data_ov020_02281058[effect->player & 1].count;
    if (count <= 3) {
        return 0;
    }
    for (i = 0; i < count; i++) {
        if (func_ov020_02246d1c(effect->player, 1, (u16)data_ov020_0228104c[effect->player & 1].hand[i].id) != 0) {
            return 0;
        }
        count = data_ov020_0228104c[effect->player & 1].handCount;
    }
    return 1;
}
