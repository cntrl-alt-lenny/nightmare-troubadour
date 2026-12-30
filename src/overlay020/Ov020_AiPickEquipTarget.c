typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
} Ov020Effect;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_FitsSlotEquipTarget(Ov020Effect *effect, int player, int slot);
extern int Ov020_GetSlotAttack(int player, int slot);
extern int func_ov020_021c06bc(int player, int slot, int a);
extern int func_ov020_021c1980(int player, int slot, int mode);
extern u32 Card_GetType(int id);
extern int func_ov020_021bce70(int player, int slot, int sourceId);

int Ov020_AiPickEquipTarget(Ov020Effect *effect, int player, int exclude, int allowFallback) {
    int i;
    int bestSlot = -1;
    int bestScore = -1;
    int score;

    for (i = 0; i < 5; i++) {
        if (i == exclude) {
            continue;
        }
        if (func_ov020_021ca8b8(player, i)->unk0 == 0) {
            continue;
        }
        if (func_ov020_021ca8b8(player, i)->unkC == 0) {
            continue;
        }
        if (Ov020_FitsSlotEquipTarget(effect, player, i) == 0) {
            continue;
        }
        score = Ov020_GetSlotAttack(player, i);
        if (player != func_ov020_021c06bc(player, i, 1)) {
            continue;
        }
        if (func_ov020_021c1980(player, i, 1) == 0) {
            continue;
        }
        switch (effect->id) {
        case 0x165d:
            score -= 1000;
            if (score < 1000) {
                score = -1;
            }
            break;
        case 0x1318:
        case 0x1661:
            score -= 500;
            if (score < 1500) {
                score = -1;
            }
            break;
        }
        switch (func_ov020_021ca8b8(player, i)->unk0) {
        case 0xff8:
        case 0x112d:
            if (effect->id == 0x1238) {
                return i;
            }
            break;
        case 0x1193:
            score += 500;
            break;
        case 0x13c3:
            if (effect->id != 0x150c) {
                score = -1;
            }
            break;
        case 0x1596:
            score = -1;
            break;
        }
        if (Card_GetType(effect->id) != 0x17) {
            if (func_ov020_021bce70(player, i, 0x1660) != 0) {
                score = -1;
            }
        }
        if (bestScore < score) {
            bestScore = score;
            bestSlot = i;
        }
    }
    if (allowFallback != 0 && bestSlot == -1) {
        for (i = 0; i < 5; i++) {
            if (i == exclude) {
                continue;
            }
            if (func_ov020_021ca8b8(player, i)->unk0 == 0) {
                continue;
            }
            if (func_ov020_021ca8b8(player, i)->unkC == 0) {
                continue;
            }
            if (Ov020_FitsSlotEquipTarget(effect, player, i) != 0) {
                return i;
            }
        }
    }
    return bestSlot;
}
