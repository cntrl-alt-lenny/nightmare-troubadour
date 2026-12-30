typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    char pad0[0xa4];
    int count;
    int first;
    char padAC[0xcc - 0xac];
} Ov020HandView;

typedef struct Ov020BoardMarkers {
    char pad0[0x3e0];
    Ov020HandView hands[2];
    char pad578[0x588 - 0x578];
    u32 selectable[2];
} Ov020BoardMarkers;

typedef struct {
    int randomSeed;
    int localPlayer;
} Ov020DuelInfo;

typedef struct {
    u16 unk0;
} Unk_022834ac;

extern Ov020DuelInfo gOv020_DuelInfo;
extern Unk_022834ac data_ov020_022834ac;
extern int func_ov020_0222c148(int player, int area, int index);
extern void Ov020_SetBoardCursor(struct Ov020BoardMarkers *board, int player, int area, int index);

void func_ov020_0226784c(Ov020BoardMarkers *board, int setCursor) {
    int pass;
    int side;
    int i;
    int count;
    int index;

    if (data_ov020_022834ac.unk0 == 0) {
        return;
    }
    for (pass = 0; pass < 2; pass++) {
        side = gOv020_DuelInfo.localPlayer ^ pass;
        board->selectable[side] = 0;
        for (i = 0; i <= 10; i++) {
            if (func_ov020_0222c148(side, i, 0) & 0x800) {
                board->selectable[side] |= 1 << i;
                if (setCursor) {
                    Ov020_SetBoardCursor(board, side, i, 0);
                }
                setCursor = 0;
            }
        }
        count = board->hands[side].count;
        if (count >= 8) {
            count = 8;
        }
        for (i = count - 1; i >= 0; i--) {
            index = i + board->hands[side].first;
            if (func_ov020_0222c148(side, 11, index) & 0x800) {
                board->selectable[side] |= 1 << (i + 16);
                if (setCursor) {
                    Ov020_SetBoardCursor(board, side, 11, index);
                }
                setCursor = 0;
            }
        }
    }
}
