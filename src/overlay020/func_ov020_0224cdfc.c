typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
    u32 unk4;
    int unk8;
    int unkC;
    u32 unk10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    int unk0;
    u8 pad4[0x7c8];
} UnkPlayer;

extern UnkPlayer data_ov020_0228104c[];
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Card_IsEffectMonster(int id);
extern int func_0202b314(int id);

int func_ov020_0224cdfc(Ov020Effect *effect) {
    int i, j;
    int count = 0;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 5; j++) {
            if (func_ov020_021ca8b8(i, j)->id != 0) {
                if (Card_IsEffectMonster(func_ov020_021ca8b8(i, j)->id) != 0) {
                    count++;
                }
            }
        }
    }
    if (data_ov020_0228104c[(1 - effect->player) & 1].unk0 <= count * 500) {
        return 1;
    }
    count = 0;
    for (j = 0; j < 5; j++) {
        if (func_ov020_021ca8b8(1 - effect->player, j)->id != 0 &&
            func_ov020_021ca8b8(1 - effect->player, j)->unkC == 0) {
            count++;
        }
        if (func_ov020_021ca8b8(effect->player, j)->id != 0 &&
            func_ov020_021ca8b8(effect->player, j)->unkC == 0) {
            if (func_0202b314(func_ov020_021ca8b8(effect->player, j)->id) != 0) {
                return 0;
            }
        }
    }
    return count > 0;
}
