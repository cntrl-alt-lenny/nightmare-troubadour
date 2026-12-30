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
    u32 version : 3;
    u32 unk4_3 : 1;
    u32 unk4_4 : 28;
} Struct_02096fa8;

typedef struct {
    char pad0[0xa0];
    int player;
    int count;
    int first;
    char padAC[8];
    int shuffleTicks;
    char padB8[4];
    u32 revealed[4];
} Ov020HandView;

extern Ov020DuelInfo gOv020_DuelInfo;
extern Struct_02096fa8 data_02096fa8;
extern int data_ov020_0227d78c[2];
extern int data_ov020_0227d784[2];

void func_ov020_02259d40(Ov020Point *out, Ov020HandView *hand, int index) {
    Ov020Point p;
    int spacing, count, localPlayer, player, opponent;
    int lift;

    localPlayer = gOv020_DuelInfo.localPlayer;
    player = hand->player;
    opponent = localPlayer ^ 1;
    spacing = (1 - 2 * (player == opponent)) * 21;
    count = hand->count;
    if (count == 0) {
        p.x = 152;
    } else if (count <= 8) {
        p.x = 152 - ((count - 1) * spacing + (player == localPlayer)) / 2 + index * spacing;
    } else {
        int offset = index - hand->first;
        int base;

        if (offset < -1) {
            offset = -1;
        }
        base = data_ov020_0227d78c[player == opponent];
        if (offset >= 8) {
            offset = 8;
        }
        p.x = base + offset * spacing;
    }
    lift = hand->shuffleTicks - 8;
    if (lift < 0) {
        lift = -lift;
    }
    lift = (8 - lift) * 3;
    p.y = data_ov020_0227d784[player == opponent] + (player == opponent ? -lift : lift);
    if (data_02096fa8.unk4_3) {
        p.x -= 48;
    }
    *out = p;
}
