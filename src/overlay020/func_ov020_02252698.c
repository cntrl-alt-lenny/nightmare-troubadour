typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
} Ov020Effect;

typedef struct {
    int lifePoints;
    char pad4[0x7c8];
} UnkPlayer;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} Unk_021ca8b8;

extern UnkPlayer data_ov020_0228104c[];
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_GetSlotAttack(int player, int slot);
extern int Ov020_AiFindPreferredTribute(int player, int forSummon);

int func_ov020_02252698(Ov020Effect *effect) {
    int i;
    int sum = 0;
    int value;

    for (i = 0; i <= 10; i++) {
        if (func_ov020_021ca8b8(effect->player, i)->id != 0) {
            sum += Ov020_GetSlotAttack(effect->player, i) / 2;
        }
    }
    if (data_ov020_0228104c[(1 - effect->player) & 1].lifePoints <= sum) {
        return 1;
    }
    value = Ov020_AiFindPreferredTribute(effect->player, 0);
    if (value >= 0) {
        if (Ov020_GetSlotAttack((u8)value, (u8)((u16)value >> 8)) >= 1000) {
            return 1;
        }
    }
    return 0;
}
