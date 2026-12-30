typedef unsigned int u32;

typedef struct {
    char pad0[4];
    u32 unk4_0 : 3;
    u32 unk4_3 : 1;
} Struct_02096fa8;

typedef struct {
    int randomSeed;
    int localPlayer;
} Ov020DuelInfo;

extern Struct_02096fa8 data_02096fa8;
extern int data_ov020_0227d9c0;
extern Ov020DuelInfo gOv020_DuelInfo;

int func_ov020_02268c28(int unused, int player, int x) {
    int column;

    if (data_02096fa8.unk4_3) {
        x += 48;
    }
    column = (x - data_ov020_0227d9c0 + 12) / 25;
    if (column <= 0) {
        column = 0;
    }
    if (column > 4) {
        column = 4;
    }
    if (player == (gOv020_DuelInfo.localPlayer ^ 1)) {
        return 9 - column;
    }
    return column + 5;
}
