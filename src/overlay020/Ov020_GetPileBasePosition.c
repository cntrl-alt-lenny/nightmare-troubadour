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

extern Ov020DuelInfo gOv020_DuelInfo;
extern Struct_02096fa8 data_02096fa8;
extern int data_ov020_0227d7ac[2];
extern int data_ov020_0227d7a4[2];
extern int data_ov020_0227d79c[2];
extern Ov020Point data_ov020_0227d7b4[2];

void Ov020_GetPileBasePosition(Ov020Point *out, int player, int area) {
    Ov020Point p;

    switch (area) {
    case 10:
        p.x = data_ov020_0227d7ac[(player == (gOv020_DuelInfo.localPlayer ^ 1)) ^ 1];
        p.y = data_ov020_0227d7a4[player == (gOv020_DuelInfo.localPlayer ^ 1)] +
                data_ov020_0227d79c[player == (gOv020_DuelInfo.localPlayer ^ 1)];
        break;
    case 12:
        p.x = data_ov020_0227d7ac[(player == (gOv020_DuelInfo.localPlayer ^ 1)) ^ 1];
        p.y = data_ov020_0227d7a4[player == (gOv020_DuelInfo.localPlayer ^ 1)];
        break;
    case 13:
        p.x = data_ov020_0227d7ac[player == (gOv020_DuelInfo.localPlayer ^ 1)];
        p.y = data_ov020_0227d7a4[player == (gOv020_DuelInfo.localPlayer ^ 1)];
        break;
    case 14:
        p.x = data_ov020_0227d7ac[player == (gOv020_DuelInfo.localPlayer ^ 1)];
        p.y = data_ov020_0227d7a4[player == (gOv020_DuelInfo.localPlayer ^ 1)] +
                data_ov020_0227d79c[player == (gOv020_DuelInfo.localPlayer ^ 1)];
        break;
    case 15: {
        Ov020Point *entry = &data_ov020_0227d7b4[player == (gOv020_DuelInfo.localPlayer ^ 1)];

        p.x = entry->x;
        p.y = entry->y;
        break;
    }
    }
    if (data_02096fa8.unk4_3) {
        p.x -= 48;
    }
    *out = p;
}
