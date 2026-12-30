typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    int unk0;
    int substep;
    int unk8;
} Ov020AiState;

typedef struct {
    u8 pad0[0x9b0];
    int turnPlayer;
    int turnCount;
} Unk_0228204c;

typedef struct {
    u8 pad0[0x14];
    u32 unk14;
} Unk_021ca8b8;

extern Ov020AiState data_ov020_0227f858;
extern Unk_0228204c data_ov020_0228204c;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_02247570(int player);
extern int func_ov020_021c9f7c(int player);
extern int func_ov020_021ca054(int player);
extern int func_ov020_021c477c(int player, int cardId, int exceptSlot);
extern int func_ov020_02255d2c(int player);
extern int Ov020_AiFindPreferredTribute(int player, int forSummon);
extern int func_ov020_02248c90(int player, int arg1);
extern int func_ov020_02248fa8(int player);
extern int func_ov020_02255f60(int player, int handIndex, int setMonster);
extern int Ov020_AiCompareBoards(int player);
extern int func_ov020_02250d90(int player);
extern int func_ov020_02251674(int player);
extern int func_ov020_02248414(int player, int *setMonster);

int func_ov020_022559ac(void) {
    int player = data_ov020_0228204c.turnPlayer;
    int setMonster;
    int handIndex;
    int result;

    switch (data_ov020_0227f858.substep) {
    case 0:
        if (data_ov020_0228204c.turnCount == 0) {
            return 1;
        }
        if (((func_ov020_021ca8b8(player, 11)->unk14 >> 17) & 1) ||
                !func_ov020_02247570(player) ||
                (!func_ov020_021c9f7c(player) && !func_ov020_021ca054(player)) ||
                func_ov020_021c477c(1 - player, 0x1102, -1) > 0) {
            data_ov020_0227f858.substep++;
            return 0;
        }
        if (func_ov020_02255d2c(player)) {
            return 0;
        }
        if (func_ov020_021c9f7c(player)) {
            handIndex = -1;
            if (Ov020_AiFindPreferredTribute(player, 1) >= 0) {
                handIndex = func_ov020_02248c90(player, 1);
            } else if (func_ov020_02248fa8(player)) {
                handIndex = func_ov020_02248c90(player, 0);
            }
            if (handIndex == -1) {
                handIndex = func_ov020_02248c90(player, -1);
            }
            if (handIndex >= 0) {
                if (func_ov020_02255f60(player, handIndex, 0) == 0) {
                    return 0;
                }
            }
        }
        data_ov020_0227f858.substep++;
        return 0;
    case 1:
        if (Ov020_AiCompareBoards(player) >= 0) {
            if (func_ov020_02248fa8(player)) {
                return 1;
            }
        }
        data_ov020_0227f858.substep++;
        data_ov020_0227f858.unk8 = 0;
        return 0;
    case 2:
        if (func_ov020_02250d90(player)) {
            data_ov020_0227f858.substep = 0;
            return 0;
        }
        data_ov020_0227f858.substep++;
        return 0;
    case 3:
        if (func_ov020_02251674(player)) {
            data_ov020_0227f858.substep = 0;
            return 0;
        }
        data_ov020_0227f858.substep++;
        return 0;
    case 4:
        if (!func_ov020_02247570(player) ||
                ((func_ov020_021ca8b8(player, 11)->unk14 >> 17) & 1) ||
                (!func_ov020_021c9f7c(player) && !func_ov020_021ca054(player))) {
            data_ov020_0227f858.substep++;
            return 0;
        }
        handIndex = func_ov020_02248414(player, &setMonster);
        if (handIndex >= 0 && setMonster == 0) {
            result = func_ov020_02255f60(player, handIndex, 0);
            if (result == 0) {
                return 0;
            }
            if (result > 0) {
                data_ov020_0227f858.substep = 1;
                return 0;
            }
        }
        return 1;
    default:
        return 1;
    }
}
