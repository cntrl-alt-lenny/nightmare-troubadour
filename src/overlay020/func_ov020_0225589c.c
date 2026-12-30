typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    int unk0;
    int substep;
} Ov020AiState;

typedef struct {
    u8 pad0[0x9b0];
    int turnPlayer;
} Unk_0228204c;

typedef struct {
    u8 pad0[0x14];
    u32 unk14;
} Unk_021ca8b8;

extern Ov020AiState data_ov020_0227f858;
extern Unk_0228204c data_ov020_0228204c;

extern int func_ov020_02247570(int player);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021c9f7c(int player);
extern int func_ov020_021ca054(int player);
extern int func_ov020_02248414(int player, int *setMonster);
extern int func_ov020_02255f60(int player, int handIndex, int setMonster);

int func_ov020_0225589c(void) {
    int player = data_ov020_0228204c.turnPlayer;
    int setMonster;
    int handIndex;

    switch (data_ov020_0227f858.substep) {
    case 0:
        if (!func_ov020_02247570(player) ||
                ((func_ov020_021ca8b8(player, 11)->unk14 >> 17) & 1) ||
                (!func_ov020_021c9f7c(player) && !func_ov020_021ca054(player))) {
            data_ov020_0227f858.substep++;
            return 0;
        }
        handIndex = func_ov020_02248414(player, &setMonster);
        if (handIndex > -1) {
            if (func_ov020_02255f60(player, handIndex, setMonster)) {
                data_ov020_0227f858.substep++;
            }
            return 0;
        }
        data_ov020_0227f858.substep++;
        return 0;
    default:
        return 1;
    }
}
