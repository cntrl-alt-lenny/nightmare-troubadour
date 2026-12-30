typedef unsigned int u32;

typedef struct {
    int x;
    int y;
} Ov020Point;

typedef struct {
    int unk0;
    int localPlayer;
} Ov020DuelInfo;

typedef struct {
    int unk0;
    u32 unk4_0 : 3;
    u32 unk4_3 : 1;
} Struct_02096fa8;

typedef struct {
    char pad0[0x2c];
} Ov020PileView;

typedef struct {
    char pad0[0xcc];
} Ov020HandView;

typedef struct {
    char pad0[0x280];
    Ov020PileView piles[2][4];
    Ov020HandView hands[2];
} Ov020BoardEntries;

extern Ov020DuelInfo gOv020_DuelInfo;
extern Struct_02096fa8 data_02096fa8;
extern int data_ov020_0227d9c0[2];
extern int data_ov020_0227d9b0[2];
extern Ov020Point data_ov020_0227d9b8;

extern void Ov020_GetPileBasePosition(Ov020Point *out, int player, int area);
extern void Ov020_GetPileTopPosition(Ov020Point *out, Ov020PileView *pile);
extern void func_ov020_02259d40(Ov020Point *out, Ov020HandView *hand, int index);

void func_ov020_02268c9c(Ov020Point *out, Ov020BoardEntries *board, int player, int area, int index) {
    Ov020Point point;
    int other = gOv020_DuelInfo.localPlayer ^ 1;
    int isOpponent = player == other;
    int twiceOpponent = isOpponent * 2;
    int direction = 1 - twiceOpponent;
    int slot;

    switch (area) {
    case 10:
        Ov020_GetPileBasePosition(out, player, area);
        return;
    case 12:
    case 13:
    case 14:
    case 15:
        Ov020_GetPileTopPosition(out, &board->piles[player][area - 12]);
        return;
    case 11:
        func_ov020_02259d40(out, &board->hands[player], index);
        return;
    }
    slot = area + index;
    if (slot < 10) {
        int side = player == other;
        point.x = data_ov020_0227d9c0[side] + (slot % 5) * (direction * 25);
        point.y = data_ov020_0227d9b0[side] + (slot / 5) * (direction * 27);
    } else if (area <= 4) {
        int side = player == other;
        point.x = data_ov020_0227d9c0[side] + (area % 5) * (direction * 25);
        point.y = data_ov020_0227d9b0[side];
    } else {
        point = data_ov020_0227d9b8;
    }
    if (data_02096fa8.unk4_3) {
        point.x -= 48;
    }
    *out = point;
}
